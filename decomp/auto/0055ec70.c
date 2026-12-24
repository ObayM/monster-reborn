#include "../decomp.h"

/* nudges a signed counter away from zero, runs a virtual check, then calls [[self+4]]+0x48 with that field as argument */
GAME_FN(0x55ec70, THISCALL, uint32_t, sub_55ec70, (uint32_t *self)) {
    uint32_t raw = FIELD(uint32_t, self, 0x18);
    int32_t counter = (int32_t)raw;
    uint32_t delta;

    if (counter > 0) {
        delta = 1;
    } else if (counter < 0) {
        delta = 0xffffffffu;
    } else {
        delta = 0;
    }
    FIELD(uint32_t, self, 0x18) = raw + delta;

    if ((CALL_THIS(FIELD(uint32_t, (uint32_t *)FIELD(uint32_t, self, 0x0), 0x1c), self) & 0xff) == 0) {
        return 0;
    }

    FIELD(uint32_t, self, 0x18) = 1;

    {
        uint32_t p = FIELD(uint32_t, self, 0x4);
        uint32_t q = FIELD(uint32_t, (uint32_t *)p, 0x0);
        uint32_t fn = FIELD(uint32_t, (uint32_t *)q, 0x48);
        return CALL_THIS(fn, q, p);
    }
}
