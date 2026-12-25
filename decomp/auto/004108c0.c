#include "../decomp.h"

/* resets the embedded object at +0xc, applies/advances the display mode sequence, then updates the selected menu item */
GAME_FN(0x4108c0, THISCALL, uint32_t, sub_4108c0, (uint8_t *self, uint32_t mode)) {
    uint8_t *sub = self + 0xc;
    uint8_t ok;
    uint32_t sel;

    CALL(sub_4a8a10, sub);

    switch (mode) {
    default:
        CALL(sub_4a8a70, sub, 0x320, 0x258, 1, 0x10);
        /* fall through */
    case 0x18:
        CALL(sub_4a8a70, sub, 0x320, 0x258, 1, 0x18);
        /* fall through */
    case 0x20:
        CALL(sub_4a8a70, sub, 0x320, 0x258, 1, 0x20);
        /* fall through */
    case 0:
        CALL(sub_4a8a70, sub, 0x320, 0x258, 0, 0);
        break;
    }

    CALL(sub_4a8be0, sub);
    ok = (uint8_t)CALL(sub_4a8d40, sub);
    sel = CALL_THIS(0x4a8d80, sub);
    if (ok == 0) {
        sel = 0;
    }
    GAME_VAR(uint32_t, 0x5eb610) = sel;
    return CALL_THIS(AT_Menu_CheckSelectedItem, self + 0x240, sel);
}
