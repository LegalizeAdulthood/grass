#ifndef GRASS_CONCORDANCE_UTILITY_H
#define GRASS_CONCORDANCE_UTILITY_H

#ifndef GRASS_CONCORDANCE_STDTYPES_H
#include <stdtypes.H>
#endif

/* @FPUB */
char* format (const char* fmt, ...);
const char* cmd2name(const char* argv0, const char* argv1 = "");
int rtoi(const char * roman);
const char* itor(int i);
bool fcopy(const char* orig, const char* dest);
bool fexist(const char* file);
const char * encode(const char * data);
const char * decode(const char * data);

int  stricmp(const char*, const char*);

const char* esc(const char*);

#define ODD(x)   (x & 1)
#define EVEN(x) !(x & 1) 

#ifdef GRASS_CONCORDANCE_UTILITY_CPP
char temporary_string[1024];
#else
extern char temporary_string[1024];
#endif


/* @END */
#endif // GRASS_CONCORDANCE_UTILITY_H

