#include "../decomp.h"

/* updates the selected record/time fields on self and invokes the final callback */
GAME_FN(0x43d670, THISCALL, uint32_t, sub_43d670, (uint8_t *self, uint32_t arg)) {
    uint32_t word = (uint32_t)FIELD(uint16_t, self, 0x24);
    uint32_t index, rem, lo, hi;

    uint64_t pos = CALL64(sub_45c280, word & 1u, (word >> 1) & 0x1fu, 0u);
    lo = (uint32_t)pos;
    hi = (uint32_t)(pos >> 32);

    if (FIELD(uint32_t, self, 0xb8) == 0) {
        return 0;
    }

    uint32_t sel = ((~(uint32_t)GAME_VAR(uint8_t, Duel_Seats)) & 1u) ^ ((~word) & 1u);
    index = 3u + sel * 2u;

    int lit = FIELD(uint32_t, self, 0x18) == 1u && FIELD(int32_t, self, 0x1c) < 0x80 &&
              ((FIELD(int32_t, self, 0x1c) / 16) & 1) != 0;
    if (lit || (GAME_VAR(uint32_t, Cursor_CardObject) == (uint32_t)(uintptr_t)self && GAME_VAR(uint8_t, 0x5f2fe0) != 0)) {
        index++;
    }

    uint32_t mgr = GAME_VAR(uint32_t, 0x5f3024);
    int32_t value = FIELD(int32_t, FIELD(uint32_t, mgr, 0x08), index * 8u + 4u);
    int32_t quotient = value / 1000;

    uint32_t dir = FIELD(uint32_t, mgr, 0x50);
    rem = (uint32_t)(value % 1000);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, dir, 0), 0), dir, &index);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, mgr, 0), 8), mgr, index, 0xffffffffu);
    FIELD(uint32_t, FIELD(uint32_t, mgr, 0x28), index * 4u) = 0u;

    uint32_t target = arg;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, target, 0), 0x4c), target,
              FIELD(uint32_t, FIELD(uint32_t, mgr, 0x60), index * 8u + 4u),
              lo - (uint32_t)quotient, hi - rem, 0u, 0u, 0u);

    mgr = GAME_VAR(uint32_t, 0x5f33ec);
    arg = 0;
    dir = FIELD(uint32_t, mgr, 0x50);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, dir, 0), 0), dir, &arg);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, mgr, 0), 8), mgr, arg, 0xffffffffu);
    FIELD(uint32_t, FIELD(uint32_t, mgr, 0x28), arg * 4u) = 0u;
    FIELD(uint32_t, self, 0xb0) = FIELD(uint32_t, FIELD(uint32_t, mgr, 0x60), arg * 8u + 4u);

    uint32_t id = FIELD(uint32_t, FIELD(uint32_t, GAME_VAR(uint32_t, 0x5f33ec), 0x08), 0x04);
    FIELD(uint32_t, self, 0xb4) = id;
    if (id == 0u) {
        id = 10u;
    }
    FIELD(uint32_t, self, 0xb4) = id;

    return CALL(sub_480690, self + 0xac, target, lo, hi - 1u,
                     FIELD(uint32_t, self, 0xb8), 0u, 7u);
}
