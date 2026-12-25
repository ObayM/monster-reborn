#include "../decomp.h"

/* returns the window's menu handle field if the window has a menu, else 0 */
GAME_FN(0x4a4b80, THISCALL, uint32_t, Window_GetShownMenu, (uint32_t *self)) {
    if (WIN32(GetMenu, self[0x38 / 4]) == 0) {
        return 0;
    }
    return self[0x20 / 4];
}
