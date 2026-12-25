#include "../decomp.h"

/* 0 when the window has no menu. */
GAME_FN(0x4a89f0, THISCALL, uint32_t, Display_GetMenuHeight, (void *self)) {
    uint32_t menu = WIN32(GetMenu, FIELD(uint32_t, self, 0x1b4));
    if (menu != 0) {
        return FIELD(uint32_t, self, 0x1b8);
    }
    return 0;
}
