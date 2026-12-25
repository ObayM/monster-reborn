#include "../decomp.h"

/* stores a 32-bit value into field 0x10 of the object */
GAME_FN(0x41b050, THISCALL, void, CardInfo_SetCard, (uint8_t *self, uint32_t value)) {
    FIELD(uint32_t, self, 0x10) = value;
}
