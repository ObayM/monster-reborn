/* An object that holds a surface and passes calls on to it. TextImage (vtable TextImage_Vtable) is one */
#pragma once
#include "surface.h"

typedef struct SurfaceHolder {
    uint32_t vtbl;              /* 0x00 */
    uint8_t owns;               /* 0x04 */
    Surface *surface;           /* 0x08 */
} SurfaceHolder;
_Static_assert(sizeof(SurfaceHolder) == 0x0c, "SurfaceHolder");
