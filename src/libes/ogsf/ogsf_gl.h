#ifndef GRASS_OGSF_GL_H
#define GRASS_OGSF_GL_H

#if __has_include(<windows.h>)
#ifndef NOMINMAX
#define NOMINMAX
#endif
// The legacy vector and color headers also define these names.
#pragma push_macro("FLOAT")
#pragma push_macro("FIXED")
#pragma push_macro("POINT")
#pragma push_macro("POINTS")
#undef FLOAT
#undef FIXED
#undef POINT
#undef POINTS
#include <windows.h>
#pragma pop_macro("POINTS")
#pragma pop_macro("POINT")
#pragma pop_macro("FIXED")
#pragma pop_macro("FLOAT")
#endif

#if __has_include(<GL/gl.h>)
#include <GL/gl.h>
#include <GL/glu.h>
#else
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#endif

#endif
