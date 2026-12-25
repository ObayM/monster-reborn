#include "../decomp.h"

/* Tries a quick shared-state path and, otherwise, builds and finalises a temporary copy of part of the object */
GAME_FN(0x564af0, THISCALL, uint32_t, sub_564af0, (uint8_t *self)) {
    uint32_t out4 = ORIG_STACK(uint32_t, 0x04);
    uint32_t out8 = ORIG_STACK(uint32_t, 0x08);
    uint32_t scratch = ORIG_STACK(uint32_t, 0x0c);
    uint32_t obj[25];
    uint8_t *ob = (uint8_t *)obj;
    uint32_t vt;
    uint32_t r;
    uint32_t n1;
    uint32_t n2;

    obj[0]  = ORIG_STACK(uint32_t, 0x10);
    obj[1]  = ORIG_STACK(uint32_t, 0x14);
    obj[2]  = ORIG_STACK(uint32_t, 0x18);
    obj[3]  = ORIG_STACK(uint32_t, 0x1c);
    obj[4]  = ORIG_STACK(uint32_t, 0x20);
    obj[5]  = ORIG_STACK(uint32_t, 0x24);
    obj[6]  = ORIG_STACK(uint32_t, 0x28);
    obj[7]  = ORIG_STACK(uint32_t, 0x2c);
    obj[8]  = ORIG_STACK(uint32_t, 0x30);
    obj[9]  = ORIG_STACK(uint32_t, 0x34);
    obj[10] = ORIG_STACK(uint32_t, 0x38);
    obj[11] = ORIG_STACK(uint32_t, 0x3c);
    obj[12] = ORIG_STACK(uint32_t, 0x40);
    obj[13] = ORIG_STACK(uint32_t, 0x44);
    obj[14] = ORIG_STACK(uint32_t, 0x48);
    obj[15] = ORIG_STACK(uint32_t, 0x4c);
    obj[16] = ORIG_STACK(uint32_t, 0x50);
    obj[17] = ORIG_STACK(uint32_t, 0x54);
    obj[18] = ORIG_STACK(uint32_t, 0x58);
    obj[19] = ORIG_STACK(uint32_t, 0x5c);
    obj[20] = ORIG_STACK(uint32_t, 0x60);
    obj[21] = ORIG_STACK(uint32_t, 0x64);
    obj[22] = ORIG_STACK(uint32_t, 0x68);
    obj[23] = ORIG_STACK(uint32_t, 0x6c);

    vt = FIELD(uint32_t, self, 0x00);
    r = CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt, 0x3c), self);
    if ((uint8_t)r == 0) {
        CALL(Font_Measure, self + 0x80, &out4, &out8);

        if (out4 == 0 || out8 == 0) {
            out4 = 1;
            out8 = 1;
        }

        if (FIELD(uint8_t, self, 0xd4) != 0) {
            uint32_t tmp = out4;
            out4 = out8;
            out8 = tmp;
        }

        vt = FIELD(uint32_t, self, 0x00);
        r = CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt, 0x68), self, out4, out8, 1);
        if (r != 0) {
            return 1;
        }
    }

    CALL(sub_560e50, ob);

    n1 = GAME_VAR(uint32_t, 0x5da354);
    CALL(String_AssignSub, ob + 0x10, self + 0x84, 0, n1);

    FIELD(uint32_t, ob, 0x20) = FIELD(uint32_t, self, 0x94);
    FIELD(uint32_t, ob, 0x28) = FIELD(uint32_t, self, 0x9c);
    n2 = GAME_VAR(uint32_t, 0x5da354);
    FIELD(uint32_t, ob, 0x2c) = FIELD(uint32_t, self, 0xa0);
    FIELD(uint32_t, ob, 0x24) = FIELD(uint32_t, self, 0x98);
    FIELD(uint32_t, ob, 0x30) = FIELD(uint32_t, self, 0xa4);

    CALL(String_AssignSub, ob + 0x34, self + 0xa8, 0, n2);

    FIELD(uint32_t, ob, 0x48) = FIELD(uint32_t, self, 0xbc);
    FIELD(uint32_t, ob, 0x44) = FIELD(uint32_t, self, 0xb8);
    FIELD(uint8_t,  ob, 0x4e) = FIELD(uint8_t,  self, 0xc2);
    FIELD(uint8_t,  ob, 0x4c) = FIELD(uint8_t,  self, 0xc0);
    FIELD(uint32_t, ob, 0x58) = FIELD(uint32_t, self, 0xcc);
    FIELD(uint8_t,  ob, 0x4d) = FIELD(uint8_t,  self, 0xc1);
    scratch = (scratch & 0xffffff00u) | (uint32_t)FIELD(uint8_t, self, 0xd4);
    FIELD(uint32_t, ob, 0x50) = FIELD(uint32_t, self, 0xc4);
    FIELD(uint32_t, ob, 0x54) = FIELD(uint32_t, self, 0xc8);
    FIELD(uint32_t, ob, 0x5c) = FIELD(uint32_t, self, 0xd0);

    CALL(sub_560ec0, ob, scratch);
    CALL(sub_561250, ob);
    CALL(Blit_DispatchByMode, self, ob, 0, 0, 0, 0, 0);

    FIELD(uint32_t, self, 0xd8) = 2;
    FIELD(uint32_t, ob, 0x00) = 0x5db48c;
    CALL(StrPair_Destroy, ob + 0x0c);
    CALL(sub_4969f0, ob);

    return 0;
}
