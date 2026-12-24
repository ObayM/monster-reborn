#include "../decomp.h"

/* constructor: initializes base/sub-objects, builds a combined string, and passes it to the sub-object's virtual slot 0 */
GAME_FN(0x4166f0, THISCALL, uint32_t, sub_4166f0, (uint8_t *self, uint32_t a1, uint32_t a2, uint32_t a3)) {
    uint32_t byval[4];
    uint8_t *gf = (uint8_t *)guest_frame();
    uint8_t *sub = self + 0x20;
    uint32_t ra, rb, vtbl, src1, w0, w1, w2, w3;
    uint32_t *tmp;
    uint8_t flag;
    uint8_t *g;

    FIELD(uint32_t, gf, 0x10) = (uint32_t)self;
    CALL_THIS(0x45cf80, self, (uint32_t)((((uint8_t)FIELD(uint32_t, gf, 0x4c)) != 0) + 1));

    FIELD(uint32_t, self, 0x14) = FIELD(uint32_t, gf, 0x48);
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint8_t, self, 0x1c) = (uint8_t)FIELD(uint32_t, gf, 0x4c);
    FIELD(uint32_t, gf, 0x4c) = (uint32_t)sub;

    CALL_THIS(0x417f80, sub);
    CALL_THIS(0x44c710, sub + 0x5c);

    FIELD(uint32_t, sub, 0) = 0x5da4b0;
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;
    FIELD(uint8_t, sub, 0x7c) = (uint8_t)FIELD(uint32_t, gf, 0x4c);
    CALL_THIS(0x402850, sub + 0x7c, 0);

    FIELD(uint32_t, sub, 0) = 0x5da45c;
    FIELD(uint32_t, self, 0xb0) = 0;
    FIELD(uint32_t, self, 0xac) = 0x5da850;
    FIELD(uint32_t, self, 0xb8) = 0;
    FIELD(uint32_t, self, 0xb4) = 0;

    src1 = FIELD(uint32_t, gf, 0x44);
    FIELD(uint32_t, self, 0) = 0x5da840;
    ra = CALL_THIS(0x40e960, gf + 0x24, src1, (uint32_t)(gf + 0x4c));
    rb = CALL_THIS(0x40e960, gf + 0x14, 0x5eb5e0, (uint32_t)(gf + 0x48));

    tmp = byval;
    tmp[0] = 0;
    tmp[1] = 0x004167db;
    tmp[2] = 0x005eb5e0;
    tmp[3] = (uint32_t)(gf + 0x48);

    FIELD(uint32_t, gf, 0x44) = (uint32_t)(gf - 0x10);
    CALL_CDECL(0x40eed0, (uint32_t)((uint8_t *)byval), rb, ra);

    vtbl = FIELD(uint32_t, sub, 0);
    w0 = tmp[0];
    w1 = tmp[1];
    w2 = tmp[2];
    w3 = tmp[3];
    CALL_THIS(((uint32_t *)vtbl)[0], sub, w0, w1, w2, w3);

    CALL_THIS(0x402850, gf + 0x14, 1);
    CALL_THIS(0x402850, gf + 0x24, 1);

    flag = FIELD(uint8_t, self, 0x1c);
    FIELD(uint32_t, self, 0x0c) = 0xf01;
    if (flag != 0) {
        g = (uint8_t *)GAME_VAR(uint32_t, 0x5f3400);
        if (g != 0 && FIELD(uint8_t, g, 4) == 0) {
            FIELD(uint8_t, g, 5) = 1;
            g = (uint8_t *)GAME_VAR(uint32_t, 0x5f3400);
            FIELD(uint32_t, g, 8) = 3;
            g = (uint8_t *)GAME_VAR(uint32_t, 0x5f3400);
            FIELD(uint32_t, g, 0x10) = 0x20;
        }
    }
    return (uint32_t)self;
}
