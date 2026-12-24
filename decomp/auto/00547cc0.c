#include "../decomp.h"

/* stores a value at offset 0x224, then reinitializes related state */
GAME_FN(0x547cc0, THISCALL, uint32_t, sub_547cc0, (uint8_t *self, uint32_t value)) {
    FIELD(uint32_t, self, 0x224) = value;
    CALL_CDECL(0x547ce0);
    return CALL_THIS(0x547cf0, self);
}
