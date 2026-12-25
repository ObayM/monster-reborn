#include "../decomp.h"

/* sets mode 4 on the global state, clamps field 0x14 to 0x80, stores target (negative means 1 - field 0x18) and a value */
GAME_FN(0x413b30, CDECLCALL, void, AttackDisplay_SetTarget, (int32_t a, uint32_t b)) {
    uint8_t *g = GAME_VAR(uint8_t *, ADDR(AttackDisplay_Instance));
    int32_t v = FIELD(int32_t, g, 0x14);
    FIELD(int32_t, g, 0x10) = 4;
    if (v > 0x80) {
        v = 0x80;
    }
    FIELD(int32_t, g, 0x14) = v;
    if (a < 0) {
        FIELD(int32_t, g, 0x20) = 1 - FIELD(int32_t, g, 0x18);
        FIELD(uint32_t, g, 0x24) = b;
        return;
    }
    FIELD(int32_t, g, 0x20) = a;
    FIELD(uint32_t, g, 0x24) = b;
}
