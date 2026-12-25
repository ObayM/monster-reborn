#include "../decomp.h"

/* returns the field at 0x1b8 if the window stored at 0x1b4 has a menu, else 0 */
GAME_FN(0x4a89f0, THISCALL, uint32_t, Window_GetMenuField, (void *self)) {
    uint32_t menu = WIN32(GetMenu, FIELD(uint32_t, self, 0x1b4));
    if (menu != 0) {
        return FIELD(uint32_t, self, 0x1b8);
    }
    return 0;
}
