#include <vect32/portable_io.h>
#include "Vect.h"

struct dig_head *Cur_In_Head;
struct dig_head *Cur_Out_Head;



int dig_set_cur_in_head(struct dig_head *head)
{ Cur_In_Head = head; return 0;}

int dig_set_cur_out_head(struct dig_head *head)
{ Cur_Out_Head = head; return 0;}

struct dig_head *dig_get_cur_in_head () { return Cur_In_Head; }
struct dig_head *dig_get_cur_out_head () { return Cur_Out_Head; }

/***************************** READ ************************************/
int dig_fread_port_D (	/* DOUBLE */
    double  *buf,
    int cnt,
    FILE *fp)
{
    int ret;

    if (0 >= (ret = fread (buf, sizeof (double),  cnt, fp)))
	return (ret);
    dig_double_convert (buf, buf, cnt, Cur_In_Head);
    return (cnt);
}

int dig_fread_port_F (	/* FLOAT */
    float  *buf,
    int cnt,
    FILE *fp)
{
    int ret;

    if (0 >= (ret = fread (buf, sizeof (float),  cnt, fp)))
	return (ret);
    dig_float_convert (buf, buf, cnt, Cur_In_Head);
    return (cnt);
}

int dig_fread_port_L (	/* LONG */
    long  *buf,
    int cnt,
    FILE *fp)
{
    int ret;

    if (0 >= (ret = fread (buf, sizeof (long),  cnt, fp)))
	return (ret);
    dig_long_convert(buf, buf, ret, Cur_In_Head);
    if constexpr (sizeof(long) > LNG_SIZ) {
        if (Cur_In_Head->portable && !Cur_In_Head->lng_quick) {
            /* Portable files use signed 32-bit longs even when the host
             * word has padding bytes after the encoded value. */
            constexpr unsigned long sign = 1UL << (8 * LNG_SIZ - 1);
            for (int i = 0; i < ret; ++i) {
                if (static_cast<unsigned long>(buf[i]) & sign)
                    buf[i] -= static_cast<long>(sign << 1);
            }
        }
    }
    return ret;
}

#ifdef INCLUDE_SHORT
int dig_fread_port_S (	/* SHORT */
    short  *buf,
    int cnt,
    FILE *fp)
{
    int ret;

    if (0 >= (ret = fread (buf, sizeof (short),  cnt, fp)))
	return (ret);
    dig_short_convert (buf, buf, cnt, Cur_In_Head);
    return (cnt);
}
#endif

int dig_fread_port_I (	/* INT */
    int  *buf,
    int cnt,
    FILE *fp)
{
    int ret;
    long *lbuf;

    if (NULL == (lbuf = (long *) dig_convert_buffer (cnt * sizeof (long))))
	return (-1);

    if (0 >= (ret = fread (lbuf, sizeof (long), cnt, fp)))
	return (ret);
    dig_long_convert_to_int (lbuf, buf, cnt, Cur_In_Head);
    return (cnt);
}

int dig_fread_port_P (	/* PLUS_T */
    plus_t  *buf,
    int cnt,
    FILE *fp)
{
    int ret;
    long *lbuf;

    if (NULL == (lbuf = (long *) dig_convert_buffer (cnt * sizeof (long))))
	return (-1);

    if (0 >= (ret = fread (lbuf, sizeof (long), cnt, fp)))
	return (ret);
    dig_long_convert_to_plus_t (lbuf, buf, cnt, Cur_In_Head);
    return (cnt);
}

int dig_fread_port_C (	/* CHAR */
    char  *buf,
    int cnt,
    FILE *fp)
{
    return fread (buf,  sizeof (char), cnt, fp);
}

/***************************** WRITE ************************************/

int dig_fwrite_port_D (	/* DOUBLE */
    double  *buf,
    int cnt,
    FILE *fp)
{
    double *Ptmp;

    if (NULL == (Ptmp = dig_double_convert (buf, NULL, cnt, Cur_Out_Head)))
	return dig_out_of_memory();
    return  fwrite (Ptmp, sizeof (double),  cnt, fp);
}

int dig_fwrite_port_F (	/* FLOAT */
    float  *buf,
    int cnt,
    FILE *fp)
{
    float *Ptmp;

    if (NULL == (Ptmp = dig_float_convert (buf, NULL, cnt, Cur_Out_Head)))
	return dig_out_of_memory();
    return  fwrite (Ptmp, sizeof (float),  cnt, fp);
}

int dig_fwrite_port_L (	/* LONG */
    long  *buf,
    int cnt,
    FILE *fp)
{
    long *Ptmp;

    if (NULL == (Ptmp = dig_long_convert (buf, NULL, cnt, Cur_Out_Head)))
	return dig_out_of_memory();
    return  fwrite (Ptmp, sizeof (long),  cnt, fp);
}

#ifdef INCLUDE_SHORT
int dig_fwrite_port_S (	/* SHORT */
    short  *buf,
    int cnt,
    FILE *fp)
{
    short *Ptmp;

    if (NULL == (Ptmp = dig_short_convert (buf, NULL, cnt, Cur_Out_Head)))
	return dig_out_of_memory();
    return  fwrite (Ptmp, sizeof (short),  cnt, fp);
}
#endif

/* converts ints to longs */
int dig_fwrite_port_I (	/* INT->LONG */
    int  *buf,
    int cnt,
    FILE *fp)
{
    long *Ptmp;

    if (NULL == (Ptmp = dig_int_convert (buf, NULL, cnt, Cur_Out_Head)))
	return dig_out_of_memory();
    return  fwrite (Ptmp, sizeof (long),  cnt, fp);
}

/* converts plus_t to longs */
int dig_fwrite_port_P (	/* PLUS_T->LONG */
    plus_t  *buf,
    int cnt,
    FILE *fp)
{
    long *Ptmp;

    if (NULL == (Ptmp = dig_plus_t_convert (buf, NULL, cnt, Cur_Out_Head)))
	return dig_out_of_memory();
    return  fwrite (Ptmp, sizeof (long),  cnt, fp);
}

int dig_fwrite_port_C (	/* CHAR */
    char  *buf,
    int cnt,
    FILE *fp)
{
    return  fwrite (buf, sizeof (char),  cnt, fp);
}
