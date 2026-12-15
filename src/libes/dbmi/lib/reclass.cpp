#include <stdlib.h>
#include "gis.h"
#include <dbmi.h>
#include <stdio.h>
#include <string.h>
#include <memory>
#include <string>

static int cmp(const void *first, const void *second);
static int srch(const void *key, const void *value);

int db_rcls (dbRclsRule *rule, dbCatValI **rcl, int *num)
{
    char buf[256];
    char *key;
    int i, j, nused=0, nmax=0;
    int more;
    int oldcat, found;
    int *fcat;  /* array for index of first structure written to *lrcl for each rule */
    dbConnection connection;    
    dbString stmt;
    dbDriver *driver;
    dbHandle handle;  
    dbCursor cursor;
    dbColumn *column;
    dbValue *value;
    dbTable *table;
    dbCatValI *lrcl, *cval;
    int sqltype, ctype;

    /* allocate fcat */
    *rcl = nullptr;
    *num = 0;
    std::unique_ptr<int, decltype(&G_free)> category_offsets(
        static_cast<int *>(G_calloc(rule->count+1, sizeof(int))), G_free);
    fcat = category_offsets.get();

    /* get connection parameters */
    db_get_connection( &connection );

    /* get key column name */
    if ( rule->key != NULL )
        key = rule->key;
    else
    {    
	key = connection.keycol;
	if (!key || !*key)
	{
	    sprintf (buf, "key column was not specified");
	    G_fatal_error (buf);
	    exit(1);
	}
    }

    /* start default driver */
    driver = db_start_driver(NULL); 
    if (driver == NULL)
    {
        sprintf (buf, "cannot open dbmi driver");
        G_fatal_error (buf);
        exit(1);
    }

    std::unique_ptr<dbDriver, decltype(&db_shutdown_driver)> started(
        driver, db_shutdown_driver);

    /* open default database */
    db_init_handle (&handle);
    db_set_handle (&handle, NULL, NULL);
    const int opened = db_open_database(driver, &handle);
    db_free_handle(&handle);
    if (opened != DB_OK)
    {
        sprintf (buf, "cannot open database");
        G_fatal_error (buf);
        exit(1);
    }

    /* find size of array needed for categories to avoid reallocating */
    for(i=0;i<rule->count;i++)
    {
        const std::string sel = std::string("SELECT COUNT(*) FROM ") + rule->table +
                                " WHERE " + key + " > 0 and " + rule->where[i];

#ifdef DEBUG
	printf ("SQL: %s\n", sel.c_str());
#endif 

	db_init_string ( &stmt);
        if (db_set_string(&stmt, sel.c_str()) != DB_OK)
            return DB_FAILED;
        const int selected = db_open_select_cursor(driver, &stmt, &cursor, DB_SEQUENTIAL);
        db_free_string(&stmt);
        if (selected != DB_OK)
            return DB_FAILED;

	table = db_get_cursor_table (&cursor);

	/* fetch the data */
	if (db_fetch(&cursor, DB_NEXT, &more) != DB_OK)
	{
	    if (db_close_cursor(&cursor) != DB_OK)
	        db_free_cursor(&cursor);
	    return DB_FAILED;
	}

        column = db_get_table_column(table, 0); /* first column (key) */
	value  = db_get_column_value(column);
    
    	/* New Postgres returns count as char instead of int! */
	ctype = db_sqltype_to_Ctype( db_get_column_sqltype(column) ); 
        if ( ctype == DB_C_TYPE_INT )
            nmax += db_get_value_int(value);
	else if ( ctype == DB_C_TYPE_STRING )
	    nmax += atoi( db_get_value_string(value));
	else
	     G_fatal_error ("Count returned in not supported type");
		    
	db_close_cursor(&cursor);
    }
    
    /* alloc reclass table */
    std::unique_ptr<dbCatValI, decltype(&G_free)> output(
        static_cast<dbCatValI *>(G_calloc(nmax, sizeof(dbCatValI))), G_free);
    lrcl = output.get();

    /* SQL */
    for(i=0;i<rule->count;i++)
    {
	fcat[i+1] = fcat[i];  /* index for first structere used for next rule */
        const std::string sel = std::string("SELECT DISTINCT ") + key + " FROM " + rule->table +
                                " WHERE " + key + " > 0 and ( " + rule->where[i] +
                                " ) ORDER BY " + key;
#ifdef DEBUG
	printf ("SQL: %s\n", sel.c_str());
#endif 

	db_init_string ( &stmt);
        if (db_set_string(&stmt, sel.c_str()) != DB_OK)
            return DB_FAILED;
        const int selected = db_open_select_cursor(driver, &stmt, &cursor, DB_SEQUENTIAL);
        db_free_string(&stmt);
        if (selected != DB_OK)
            return DB_FAILED;

	table = db_get_cursor_table (&cursor);

	/* fetch the data */
	while(1)
        {
	    if (db_fetch(&cursor, DB_NEXT, &more) != DB_OK)
	    {
	        if (db_close_cursor(&cursor) != DB_OK)
	            db_free_cursor(&cursor);
	        return DB_FAILED;
	    }

	    if (!more)
	        break;  
						
            column = db_get_table_column(table, 0); /* first column (key) */

            sqltype = db_get_column_sqltype(column);
            ctype   = db_sqltype_to_Ctype(sqltype);
	    if ( ctype != DB_C_TYPE_INT ) G_fatal_error ("The column is not integer (4 bytes)");
	    
	    value  = db_get_column_value(column);
	    oldcat = db_get_value_int(value);

	    found=0;
	    for(j=0; j<= i; j++) /* go through processed rules   */
	    {
		cval = (dbCatValI *) bsearch((void *) &oldcat, &lrcl[fcat[j]], fcat[j+1]-fcat[j], sizeof(dbCatValI), srch);
	        if ( cval != NULL)            /* oldcat already exist, */
		{                             /* usually should not happen - results of rules overlap , */
	            cval->val = rule->cat[i]; /* replace by new one */
		    found = 1;
		    break;
	        }
	    }	    
	    
	    if ( found == 0 && nused < nmax) /* usually nused should be < nmax if no changes happend in DB since we found nmax */
	    {
		lrcl[nused].cat = oldcat;
		lrcl[nused].val = rule->cat[i];
		nused++;
		fcat[i+1] = nused;  /* first index for next rule */
	    }
	}
	db_close_cursor(&cursor);
    }

    db_close_database(driver);

    qsort( (void *)lrcl, nused, sizeof(dbCatValI), cmp);

    *rcl = output.release();
    *num = nused;

    return DB_OK;
}

static int cmp(const void *pa, const void *pb)
{
    const dbCatValI *p1 = static_cast<const dbCatValI *>(pa);
    const dbCatValI *p2 = static_cast<const dbCatValI *>(pb);

    if( p1->cat < p2->cat)
        return -1;
    if( p1->cat > p2->cat)
        return 1;
    return 0;
}

static int srch(const void *pa, const void *pb)
{
    const int *p1 = static_cast<const int *>(pa);
    const dbCatValI *p2 = static_cast<const dbCatValI *>(pb);

    if( *p1 < p2->cat)
        return -1;
    if( *p1 > p2->cat)
        return 1;
    return 0;
}
