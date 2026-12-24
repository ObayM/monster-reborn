#include "../decomp.h"

/* returns the window's menu handle field if the window has a menu, else 0 */
GAME_FN(0x4a4b80, THISCALL, uint32_t, Window_GetMenuOrHandle_4a4b80, (uint32_t *self)) {
    uint32_t hMenu = CALL_STD(GAME_VAR(uint32_t, 0x5da240), self[0x38 / 4]);
    if (hMenu != 0) {
        return self[0x20 / 4];
    }
    return 0;
}
