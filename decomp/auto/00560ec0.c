#include "../decomp.h"

/* stores a byte at this+0x60 */
GAME_FN(0x560ec0, THISCALL, void, sub_560ec0, (uint32_t thisPtr, uint8_t value)) {
    *(uint8_t *)(thisPtr + 0x60) = value;
}
