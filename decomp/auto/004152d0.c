#include "../decomp.h"

/* constructor: sets up object, loads "Mege/y/" + "bust_up/start.txt" via the vtable, picks random 0..2, and sets up the global at 0x5f3400 */
GAME_FN(0x4152d0, THISCALL, uint32_t, sub_4152d0, (uint8_t *self)) {
    uint8_t pad[2] = {0, 0};
    uint32_t strA[4];
    uint32_t strB[4];
    uint32_t tmp[4];
    uint8_t *sub = self + 0x18;
    uint32_t sA, sB, n, i, r;

    CALL_THIS(0x45cf80, self, 2);
    FIELD(uint32_t, self, 0x14) = 0;
    CALL_THIS(0x417f80, sub);
    CALL_THIS(0x44c710, sub + 0x5c);
    FIELD(uint32_t, sub, 0) = 0x5da4b0;
    FIELD(uint8_t, sub, 0x6c) = 0;
    FIELD(uint32_t, sub, 0x78) = 0;
    FIELD(uint32_t, sub, 0x74) = 0;
    FIELD(uint32_t, sub, 0x70) = 0;
    FIELD(uint8_t, sub, 0x7c) = pad[0];
    CALL_THIS(0x402850, sub + 0x7c, 0);
    FIELD(uint32_t, sub, 0) = 0x5da45c;
    FIELD(uint32_t, self, 0) = 0x5da810;

    sA = CALL_THIS(0x40e960, strA, (uint32_t)0x5eb814, (uint32_t)&pad[0]);
    sB = CALL_THIS(0x40e960, strB, (uint32_t)0x5eb5e0, (uint32_t)&pad[1]);
    CALL_CDECL(0x40eed0, tmp, sB, sA);
    CALL_THIS(((uint32_t *)FIELD(uint32_t, sub, 0))[0], sub, tmp[0], tmp[1], tmp[2], tmp[3]);
    CALL_THIS(0x402850, strB, 1);
    CALL_THIS(0x402850, strA, 1);

    i = 0;
    n = CALL_THIS(((uint32_t *)FIELD(uint32_t, sub, 0))[9], sub);
    if ((int32_t)n > 0) {
        do {
            CALL_THIS(((uint32_t *)FIELD(uint32_t, sub, 0))[2], sub, i, 0xffffffff);
            i++;
            n = CALL_THIS(((uint32_t *)FIELD(uint32_t, sub, 0))[9], sub);
        } while ((int32_t)i < (int32_t)n);
    }

    r = CALL_THIS(0x55c140, 0x5f25e8);
    FIELD(uint32_t, self, 0x10) = r % 3;

    if (GAME_VAR(uint32_t, 0x5f3400) != 0 && FIELD(uint8_t, GAME_VAR(uint32_t, 0x5f3400), 4) == 0) {
        FIELD(uint8_t, GAME_VAR(uint32_t, 0x5f3400), 5) = 1;
        FIELD(uint32_t, GAME_VAR(uint32_t, 0x5f3400), 8) = 3;
        FIELD(uint32_t, GAME_VAR(uint32_t, 0x5f3400), 0x10) = 0x20;
    }
    return (uint32_t)self;
}
