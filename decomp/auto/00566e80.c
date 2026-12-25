#include "../decomp.h"

/* computes a window rect for a client size, adjusting for the menu bar only if one exists */
GAME_FN(0x566e80, THISCALL, uint32_t, Window_AdjustRect, (uint8_t *self, void *rect, uint8_t *info)) {
    WIN32(SetRect, rect, 0, 0, FIELD(uint32_t, info, 0x20), FIELD(uint32_t, info, 0x24));
    uint32_t style = FIELD(uint32_t, info, 0x28);
    uint32_t menu = 0;
    if (style & 0x80000) {
        if (FIELD(uint8_t, self, 0x66) != 0) {
            menu = 1;
        } else {
            uint32_t hwnd = FIELD(uint32_t, self, 8);
            if (hwnd != 0 && WIN32(GetMenu, hwnd) != 0) {
                menu = 1;
            } else {
                style &= 0xfff7ffff;
            }
        }
    }
    return WIN32(AdjustWindowRect, rect, style, menu & 0xff);
}
