#include "../decomp.h"

GAME_FN(0x5bf4b0, CDECLCALL, void, Pointer_HideAction, (void)) {
    uint8_t *p = (uint8_t *)GAME_VAR(uint32_t, Pointer_Object);
    *(uint32_t *)(p + 0x108) = 0;
    *(uint8_t *)(p + 0x10c) = 1;
}
