#include "../decomp.h"

/* thiscall setter: stores a byte field at offset 0x42 */
GAME_FN(0x5451d0, THISCALL, void, SetField42_5451d0, (void *self, uint8_t value)) {
    *(uint8_t *)((char *)self + 0x42) = value;
}
