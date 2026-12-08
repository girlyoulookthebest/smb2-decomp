#ifndef GXTYPES_H
#define GXTYPES_H

#include "types.h"

/* GX types shared by the GX headers and the disc-format headers (gma.h) */
typedef struct
{
    u8 r, g, b, a;
} GXColor;

typedef struct
{
    u32 dummy[8];
} GXTexObj;  /* size = 0x20 */

#endif
