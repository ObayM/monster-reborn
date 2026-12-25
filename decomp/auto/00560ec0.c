#include "../decomp.h"

GAME_FN(0x560ec0, THISCALL, void, TextImage_SetVertical, (uint32_t thisPtr, uint8_t value)) {
    *(uint8_t *)(thisPtr + 0x60) = value;
}
