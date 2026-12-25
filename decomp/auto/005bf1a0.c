#include "../decomp.h"

GAME_FN(0x5bf1a0, CDECLCALL, uint32_t, Input_HasCancel, (void)) {
    return (Input_Pressed & 0x502) != 0;
}
