#pragma once

/*  @(#)dlghead.h	2.1  6/26/87  */
inline int nlines ;
inline char banner[73] ;
inline char cart_unit[41] ;
inline char source_date[11] ;
inline char orig_scale[9] ;
inline char line_3[73] ;
inline int level_code ;
inline int plani_code ;
inline int plani_zone ;
inline int plani_units ;
inline double resolution ;
inline int trans_param ;
inline int misc_records ;
inline int num_sides ;
inline int num_cats ;

struct DlgCorner
{
	char corner[3] ;
	double lat ;
	double lon ;
	double utm_n ;
	double utm_e ;
};
inline DlgCorner coors[4];

inline double params[15] ;
inline double int_params[4] ;

struct DlgCategory
{
	int read ;
	char name[21] ;
	int form_code ;
	int num_nodes ;
	int act_nodes ;
	int nta_link ;
	int ntl_link ;
	int num_areas ;
	int act_areas ;
	int atn_link ;
	int atl_link ;
	int area_list ;
	int num_lines ;
	int act_lines ;
	int line_list ;
};
inline DlgCategory cats[32];
