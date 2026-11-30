#include "../decomp.h"

/* returns the field at 0x1b8 if the window stored at 0x1b4 has a menu, else 0 */
GAME_FN(0x4a89f0, THISCALL, uint32_t, Window_GetMenuField_4a89f0, (void *self)) {
    uint32_t menu = CALL_STD(GAME_VAR(uint32_t, 0x5da240), FIELD(uint32_t, self, 0x1b4));
    if (menu != 0) {
        return FIELD(uint32_t, self, 0x1b8);
    }
    return 0;
}
