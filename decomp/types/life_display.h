/* A player's life points on the duel screen (vtable LifeDisplay_Vtable) */
#pragma once
#include "std.h"
#include "screen_object.h"
#include "number_font.h"

typedef struct LifeDisplay {
    ScreenObject base;          /* 0x00 */
    uint32_t pictures;          /* 0x10  ImageList */
    NumberFont digits;          /* 0x14 */
    int32_t player;             /* 0x20 */
    int32_t life;               /* 0x24  as shown */
    int32_t change;             /* 0x28  still to be counted off */
    int32_t source;             /* 0x2c */
    uint8_t hold;               /* 0x30  wait before counting */
    int32_t time;               /* 0x34 */
    int32_t count_time;         /* 0x38 */
    int32_t blink;              /* 0x3c */
} LifeDisplay;
_Static_assert(sizeof(LifeDisplay) == 0x40, "LifeDisplay");
_Static_assert(offsetof(LifeDisplay, life) == 0x24, "LifeDisplay.life");
