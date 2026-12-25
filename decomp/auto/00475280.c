#include "../decomp.h"

/* draws a three-part object, then notifies child components when in state 2 */
GAME_FN(0x475280, THISCALL, void, WarningWindow_Draw, (uint8_t *self, void *arg)) {
    uint32_t idx;
    int32_t i;
    uint8_t *p;

    CALL(Panel_DrawWindow, self, arg, self + 0x2c8);
    if (FIELD(uint32_t, self, 0xc4) != 2) return;
    idx = FIELD(uint32_t, self, 0xbc);
    if ((int32_t)((const uint32_t *)0x5db7a0)[idx] <= 0) return;

    i = 0;
    p = self + 0x1e8;
    do {
        uint32_t vtbl = *(const uint32_t *)p;
        CALL_THIS(*(const uint32_t *)(vtbl + 0xc), p, arg);
        idx = FIELD(uint32_t, self, 0xbc);
        i++;
        p += 0xc8;
    } while (i < (int32_t)((const uint32_t *)0x5db7a0)[idx]);
}
