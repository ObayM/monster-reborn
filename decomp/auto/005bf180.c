#include "../decomp.h"

GAME_FN(0x5bf180, CDECLCALL, uint32_t, Input_HasConfirm, (void)) {
    uint32_t v = GAME_VAR(uint32_t, Input_Pressed) & 0x201;
    return v != 0;
}
