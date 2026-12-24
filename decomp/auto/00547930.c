#include "../decomp.h"

/* stores a value at offset 0x20c of the object and refreshes some cached state */
GAME_FN(0x547930, THISCALL, uint32_t, sub_547930, (uint8_t *self, uint32_t value)) {
    *(uint32_t *)(self + 0x20c) = value;
    CALL_THIS(0x5479e0, self);
    return 0;
}
