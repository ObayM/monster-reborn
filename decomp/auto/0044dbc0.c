#include "../decomp.h"

/* per-frame cursor check: tracks repeated hover on the same position, and on the 4th hit calls a method on the object at this+0x3c */
GAME_FN(0x44dbc0, THISCALL, void, sub_44dbc0_44dbc0, (uint32_t self)) {
    uint32_t x = 0, y = 0;
    uint16_t w = 0;
    uint32_t obj, edi, cnt;

    GAME_VAR(uint32_t, 0x5f2fdc) = 0;
    GAME_VAR(uint8_t, 0x5f2fe0) = 0;

    obj = FIELD(uint32_t, self, 0xc);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0x248), 4), obj + 0x248, &x, &y);

    obj = FIELD(uint32_t, self, 0x1308);
    if (obj != 0) {
        uint32_t r = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x14), obj);
        if ((r & 0xff) != 0) goto after;
    }
    CALL_THIS(0x41e3d0, self + 0x47c, x, y);
after:
    edi = GAME_VAR(uint32_t, 0x5f2fdc);
    if (edi == 0) return;

    if (x == FIELD(uint32_t, self, 0x1318) && y == FIELD(uint32_t, self, 0x131c)) {
        cnt = FIELD(uint32_t, self, 0x1320);
        FIELD(uint32_t, self, 0x1320) = cnt + 1;
        if (cnt == 3) {
            uint16_t *p = (uint16_t *)CALL_THIS(0x418b50, edi, &w);
            uint8_t b;
            w = *p;
            b = (uint8_t)w;
            if ((((GAME_VAR(uint8_t, 0xa54e5c) ^ b) & 1) == 0 && (b & 0x3e) != 0x1a) || (w & 0x8000) != 0) {
                uint32_t arg = FIELD(uint32_t, edi, 0x10);
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0x3c), 0x24), self + 0x3c, arg);
            } else {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0x3c), 0x24), self + 0x3c, 0);
            }
        }
    } else {
        FIELD(uint32_t, self, 0x1320) = 0;
    }
    FIELD(uint32_t, self, 0x1318) = x;
    FIELD(uint32_t, self, 0x131c) = y;
}
