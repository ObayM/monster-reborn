/* What everything that is updated and drawn every frame starts with (vtable ScreenObject_Vtable) */
#pragma once
#include "std.h"

typedef struct ScreenObject {
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04  skipped by UpdateAll and DrawAll when 0 */
    uint32_t groups;            /* 0x08  bit mask UpdateAll and DrawAll select by */
    uint32_t layer;             /* 0x0c  lower ones go first */
} ScreenObject;
_Static_assert(sizeof(ScreenObject) == 0x10, "ScreenObject");
_Static_assert(offsetof(ScreenObject, layer) == 0x0c, "ScreenObject.layer");

enum {
    SCREEN_OBJECT_DELETE = 0x00,
    SCREEN_OBJECT_IS_ACTIVE = 0x04,
    SCREEN_OBJECT_UPDATE = 0x08,
    SCREEN_OBJECT_DRAW = 0x0c,
};
