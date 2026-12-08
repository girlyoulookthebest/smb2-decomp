#ifndef MATHTYPES_H
#define MATHTYPES_H

#include "types.h"

/* Vector/matrix types (mathutil.h); separate so that headers that only need the
 * types (gma.h, included by the DOL renderer) don't pull in the prototypes. */
typedef struct { float x, y, z; } Vec;
typedef struct { s16 x, y, z; } S16Vec;
typedef struct { float x, y; } Vec2d;
typedef float Mtx[3][4];
typedef float Mtx44[4][4];
typedef struct { float x, y, z, w; } Quat;

#endif
