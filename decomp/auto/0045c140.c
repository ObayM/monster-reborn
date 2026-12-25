#include "../decomp.h"

static uint64_t pair_45c140(uint32_t x, uint32_t y) { return (uint64_t)y << 32 | x; }

GAME_FN(0x45c140, CDECLCALL, uint64_t, Place_GetScreenPos, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t g = GAME_VAR(uint32_t, ADDR(Duel_Seats));
    uint32_t idx = (p1 == ((~g) & 1u)) ? 1u : 0u;
    uint32_t lo, hi;

    switch (p2) {
    case 0x0b:
        if ((int32_t)p3 < (int32_t)FIELD(uint32_t, (void *)ADDR(Hand_CardCount), p1 * 4)) {
            uint32_t base = FIELD(uint32_t, (void *)ADDR(Hand_PositionsFirst), p1 * 16);
            lo = FIELD(uint32_t, (void *)(uintptr_t)base, p3 * 8);
            hi = FIELD(uint32_t, (void *)(uintptr_t)base, p3 * 8 + 4);
        } else {
            lo = FIELD(uint32_t, (void *)ADDR(Place_HandPos), idx * 8);
            hi = FIELD(uint32_t, (void *)ADDR(Place_HandPos), idx * 8 + 4);
        }
        break;

    case 0x0c:
        if (p3 == 0) {
            return CALL64(Place_GetZonePos, p1, p2, 0);
        }
        lo = FIELD(uint32_t, (void *)ADDR(Place_FusionPos), idx * 8);
        hi = FIELD(uint32_t, (void *)ADDR(Place_FusionPos), idx * 8 + 4);
        {
            uint32_t v = FIELD(uint32_t, (void *)ADDR(Pile_FusionThickness), p1 * 4);
            if (p1 == (g & 1u)) lo -= v; else lo += v;
            hi -= v;
        }
        break;

    case 0x0d:
        if (p3 != 0) {
            return CALL64(Place_GetZonePos, p1, p2, p3);
        }
        lo = FIELD(uint32_t, (void *)ADDR(Place_DeckPos), idx * 8);
        hi = FIELD(uint32_t, (void *)ADDR(Place_DeckPos), idx * 8 + 4);
        {
            uint32_t v = FIELD(uint32_t, (void *)ADDR(Pile_DeckThickness), p1 * 4);
            if (p1 == (g & 1u)) lo += v; else lo -= v;
            hi -= v;
        }
        break;

    case 0x0e:
        if (p3 == 0) {
            return CALL64(Place_GetZonePos, p1, p2, 0);
        }
        lo = FIELD(uint32_t, (void *)ADDR(Place_GravePos), idx * 8);
        hi = FIELD(uint32_t, (void *)ADDR(Place_GravePos), idx * 8 + 4);
        {
            uint32_t v = FIELD(uint32_t, (void *)ADDR(Pile_GraveThickness), p1 * 4);
            if (p1 == (g & 1u)) lo += v; else lo -= v;
            hi -= v;
        }
        break;

    default:
        return CALL64(Place_GetZonePos, p1, p2, p3);
    }

    return pair_45c140(lo, hi);
}
