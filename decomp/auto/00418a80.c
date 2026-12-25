#include "../decomp.h"

/* Unpacks a 16-bit packed field at +0x24 into derived fields (calls Place_GetScreenPos, which returns a 64-bit edx:eax pair) */
GAME_FN(0x418a80, THISCALL, void, sub_418a80, (uint8_t *self)) {
    uint32_t w = *(uint16_t *)(self + 0x24);
    uint64_t r = CALL64(Place_GetScreenPos, w & 1, (w >> 1) & 0x1f, (w >> 6) & 0xff);
    uint32_t lo = (uint32_t)r;
    uint32_t hi = (uint32_t)(r >> 32);
    uint32_t v;
    FIELD(uint32_t, self, 0x30) = lo;
    FIELD(uint32_t, self, 0x28) = lo;
    FIELD(uint32_t, self, 0x34) = hi;
    FIELD(uint32_t, self, 0x2c) = hi;
    if (FIELD(uint8_t, self, 0x21) == 0) {
        uint32_t w2 = *(uint16_t *)(self + 0x24);
        uint32_t g = (uint8_t)~GAME_VAR(uint8_t, Duel_Seats) & 1;
        uint32_t n = ~w2 & 1;
        v = (((w2 >> 14) & 1) + ((g ^ n) * 2)) << 7;
    } else {
        v = 0;
    }
    FIELD(uint32_t, self, 0x40) = v;
    {
        uint16_t w3 = *(uint16_t *)(self + 0x24);
        FIELD(uint32_t, self, 0x14) = 0x100;
        FIELD(uint16_t, self, 0x26) = w3;
        FIELD(uint32_t, self, 0x48) = ((uint32_t)w3 >> 15) << 8;
    }
}
