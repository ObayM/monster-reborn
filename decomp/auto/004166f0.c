#include "../decomp.h"

/* constructor: sets up the base and the sub-object at +0x20, builds a "Mege/y/" + name string and passes it by value to the sub-object's virtual slot 0 */
GAME_FN(0x4166f0, THISCALL, void *, sub_4166f0, (uint8_t *self, uint32_t a1, uint32_t a2, uint32_t a3)) {
    uint32_t strA[4];
    uint32_t strB[4];
    uint32_t tmp[4];
    uint32_t p3;
    uint8_t *sub = self + 0x20;
    uint32_t ra, rb;
    uint32_t *vt;
    uint8_t *g;

    CALL_THIS(0x45cf80, self, (uint32_t)((((uint8_t)a3) != 0) + 1));
    FIELD(uint32_t, self, 0x14) = a2;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint8_t, self, 0x1c) = (uint8_t)a3;
    p3 = (uint32_t)sub;
    CALL_THIS(0x417f80, sub);
    CALL_THIS(0x44c710, sub + 0x5c);
    FIELD(uint32_t, sub, 0) = 0x5da4b0;
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;
    FIELD(uint8_t, sub, 0x7c) = (uint8_t)p3;
    CALL_THIS(0x402850, sub + 0x7c, 0);
    FIELD(uint32_t, sub, 0) = 0x5da45c;
    FIELD(uint32_t, self, 0xb0) = 0;
    FIELD(uint32_t, self, 0xac) = 0x5da850;
    FIELD(uint32_t, self, 0xb8) = 0;
    FIELD(uint32_t, self, 0xb4) = 0;
    FIELD(uint32_t, self, 0) = 0x5da840;
    ra = CALL_THIS(0x40e960, strA, a1, (uint32_t)&p3);
    rb = CALL_THIS(0x40e960, strB, 0x5eb5e0, (uint32_t)&a2);
    CALL_CDECL(0x40eed0, (uint32_t)tmp, rb, ra);
    vt = (uint32_t *)FIELD(uint32_t, sub, 0);
    CALL_THIS(vt[0], sub, tmp[0], tmp[1], tmp[2], tmp[3]);
    CALL_THIS(0x402850, strB, 1);
    CALL_THIS(0x402850, strA, 1);
    FIELD(uint32_t, self, 0xc) = 0xf01;
    if (FIELD(uint8_t, self, 0x1c) != 0) {
        g = (uint8_t *)GAME_VAR(uint32_t, 0x5f3400);
        if (g != 0 && FIELD(uint8_t, g, 4) == 0) {
            FIELD(uint8_t, g, 5) = 1;
            FIELD(uint32_t, (uint8_t *)GAME_VAR(uint32_t, 0x5f3400), 8) = 3;
            FIELD(uint32_t, (uint8_t *)GAME_VAR(uint32_t, 0x5f3400), 0x10) = 0x20;
        }
    }
    return self;
}
