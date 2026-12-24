#include "../decomp.h"

/* stores a byte at offset 0x48 of the object */
GAME_FN(0x40dd80, THISCALL, void, SetByte_48_40dd80, (uint32_t *self, uint8_t value)) {
    *(uint8_t *)((uint8_t *)self + 0x48) = value;
}
