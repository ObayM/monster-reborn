#include "../decomp.h"

/* stores a byte value at offset 0x41 of the object */
GAME_FN(0x5451c0, THISCALL, void, SetByte_5451c0, (int self, uint8_t value)) {
    *(uint8_t *)(self + 0x41) = value;
}
