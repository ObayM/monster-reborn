#include "../decomp.h"

GAME_FN(0x5bf1a0, CDECLCALL, uint32_t, Input_HasCancel, (void)) {
    return (GAME_VAR(uint32_t, Input_Pressed) & 0x502) != 0;
}
