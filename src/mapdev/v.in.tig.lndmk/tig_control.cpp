#include <string>
#include <string.h>
#include "gis.h"
#include "globals.h"

int tig_open (        /*  open a tiger file */
    int typ
)
{
int i;
  for (i=1; i<=N_TIGERS; i++) {
    if (tiger[i].type == typ) {
      if (! make_open_file(i)) {
        G_fatal_error("Cannot open TIGER Type %c file <%s>",
                      tiger[i].type, tiger[i].name ? tiger[i].name : "");
      }
      break;
    }
  }

  return 0;
}

int make_open_file (int n)
{
  if (tiger[n].fp != nullptr) { /* already open */
    rewind(tiger[n].fp);      /* set to start of file */
    return 1;
  }
  if (!tiger[n].name || !*tiger[n].name) /* no file name supplied */
    return 0;
  std::string filename(tiger[n].name);
  if ((tiger[n].fp = fopen(filename.c_str(), "rb")) != nullptr)
    return 1;
  char &type = filename.back();
  if (type >= 'A' && type <= 'Z') {
    type += 'a' - 'A'; /* try lower case */
    if ((tiger[n].fp = fopen(filename.c_str(), "rb")) != nullptr) {
      strcpy(tiger[n].name, filename.c_str());
      return 1;
    }
  }
  return 0;
}

int tig_names (void)
{
int i,len;
char *s;
  for (i=1; i<=N_TIGERS; i++) /* get all specified names */
    if ((s=tiger[i].file) != NULL) {
      tiger[i].name = static_cast<char *>(G_malloc(strlen(s) + 3));
      strcpy(tiger[i].name, s);
    }
    else
      tiger[i].name = NULL;

  for (i=1; i<=N_TIGERS; i++) /* fill in others from preceeding names */
    if (tiger[i].name == NULL)
      if ((s=tiger[i-1].name) != NULL) {
        tiger[i].name = static_cast<char *>(G_malloc(strlen(s) + 3));
        strcpy(s=tiger[i].name, tiger[i-1].name);
        len = strlen(s);
        s[len-1] = tiger[i].type; s[len] = '\0'; /* change file type */
      }

   return 0;
}

int tig_close (int typ)
{
int i;

  for (i=1; i<=N_TIGERS; i++)
    if(tiger[i].type == typ) {
      if (tiger[i].fp != NULL) {
        fclose(tiger[i].fp);
        tiger[i].fp = NULL;
      }
      break;
   }

   return 0;
}

int tig_rewind (int typ)
{
int i;

  for (i=1; i<=N_TIGERS; i++)
    if(tiger[i].type == typ) {
      if (tiger[i].fp != NULL)
        rewind(tiger[i].fp);
      break;
    }

  return 0;
}
