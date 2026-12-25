#include "../decomp.h"

/* returns one of several static 64-bit table values, with low in EAX and high in EDX */
static uint64_t Pack64_45c280(uint32_t lo, uint32_t hi) {
    return (uint64_t)lo | ((uint64_t)hi << 32);
}

GAME_FN(0x45c280, CDECLCALL, uint64_t, Place_GetZonePos, (uint32_t a1, int32_t a2, int32_t a3)) {
    uint32_t sel = (a1 == ((~(uint32_t)Duel_Seats) & 1u)) ? 1u : 0u;
    int32_t sum = (int32_t)((uint32_t)a2 + (uint32_t)a3);
    int32_t idx = a2;
    int32_t off = a3;

    if (sum <= 10) {
        idx = sum;
        off = 0;
    }

    uint32_t u = (uint32_t)idx;
    if (u > 15u) {
        return Pack64_45c280(GAME_VAR(uint32_t, 0x5db570), 300u);
    }

    switch (u) {
    case 0: case 1: case 2: case 3: case 4: {
        uint32_t k = u + sel * 5u;
        uint32_t lo = *(const uint32_t *)(ADDR(Place_MonsterPos) + k * 8u);
        uint32_t hi = *(const uint32_t *)(0x5db564u + k * 8u);
        return Pack64_45c280(lo, hi);
    }
    case 5: case 6: case 7: case 8: case 9: {
        uint32_t k = u + sel * 5u;
        uint32_t lo = *(const uint32_t *)((ADDR(TextImage_Vtable) + 0x5c) + k * 8u);
        uint32_t hi = *(const uint32_t *)((ADDR(TextImage_Vtable) + 0x60) + k * 8u);
        return Pack64_45c280(lo, hi);
    }
    case 10: {
        uint32_t lo = *(const uint32_t *)(ADDR(Place_FieldSpellPos) + sel * 8u);
        uint32_t hi = *(const uint32_t *)(0x5db5e4u + sel * 8u);
        return Pack64_45c280(lo, hi);
    }
    case 11: {
        int32_t count = *(const int32_t *)(ADDR(Hand_CardCount) + a1 * 4u);
        uint32_t lo = *(const uint32_t *)(ADDR(Place_HandPos) + sel * 8u);
        uint32_t hi = *(const uint32_t *)(0x5db60cu + sel * 8u);
        if (off < count) {
            uint32_t p = *(const uint32_t *)(ADDR(Hand_PositionsFirst) + a1 * 16u);
            lo = *(const uint32_t *)(p + (uint32_t)off * 8u);
        }
        return Pack64_45c280(lo, hi);
    }
    case 12: {
        uint32_t lo = *(const uint32_t *)(ADDR(Place_FusionPos) + sel * 8u);
        uint32_t hi = *(const uint32_t *)(0x5db5d4u + sel * 8u);
        return Pack64_45c280(lo, hi);
    }
    case 13: {
        uint32_t lo = *(const uint32_t *)(ADDR(Place_DeckPos) + sel * 8u);
        uint32_t hi = *(const uint32_t *)(0x5db5b4u + sel * 8u);
        return Pack64_45c280(lo, hi);
    }
    case 14: {
        uint32_t lo = *(const uint32_t *)(ADDR(Place_GravePos) + sel * 8u);
        uint32_t hi = *(const uint32_t *)(0x5db5c4u + sel * 8u);
        return Pack64_45c280(lo, hi);
    }
    case 15: {
        uint32_t lo = *(const uint32_t *)(ADDR(Place_Zone15Pos) + sel * 8u);
        uint32_t hi = *(const uint32_t *)(0x5db5f4u + sel * 8u);
        return Pack64_45c280(lo, hi);
    }
    default:
        return Pack64_45c280(GAME_VAR(uint32_t, 0x5db570), 300u);
    }
}
