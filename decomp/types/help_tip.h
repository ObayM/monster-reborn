/* The help text that shows up over the duel (vtable HelpTip_Vtable) */
#pragma once
#include "std.h"
#include "screen_object.h"
#include "image_list.h"

typedef struct HelpTip {
    ScreenObject base;          /* 0x00 */
    int32_t shown;              /* 0x10  the text on screen, -1 for none */
    int32_t time;               /* 0x14  to 0x100 */
    uint16_t spot;              /* 0x18  bit 0 player, bits 1 to 5 place, 6 to 13 index */
    Layout pictures;            /* 0x1c  duel/help/help.txt */
} HelpTip;
_Static_assert(sizeof(HelpTip) == 0xa8, "HelpTip");
_Static_assert(offsetof(HelpTip, pictures) == 0x1c, "HelpTip.pictures");
