#include "../decomp.h"

/* selects a value from either the argument or a lookup table depending on a mode field, storing it at 0x10 */
GAME_FN(0x43a8f0, THISCALL, uint32_t, sub_43a8f0, (uint8_t *self, int32_t param)) {
    int32_t mode = FIELD(int32_t, self, 0x38);
    if (mode < 0x2a) {
        FIELD(uint8_t, self, 0x19) = 1;
        FIELD(uint32_t, self, 0x10) = (uint32_t)param;
        return (uint32_t)param;
    }
    if (mode <= 0x2e) {
        uint32_t tbl = FIELD(uint32_t, self, 0x1ac);
        uint32_t val = FIELD(uint32_t, (uint8_t *)tbl, (uint32_t)param * 4);
        FIELD(uint8_t, self, 0x19) = 1;
        FIELD(uint32_t, self, 0x10) = val;
        return val;
    }
    FIELD(uint8_t, self, 0x19) = 1;
    FIELD(uint32_t, self, 0x10) = (uint32_t)param;
    return (uint32_t)mode;
}
