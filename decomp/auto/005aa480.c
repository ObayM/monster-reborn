#include "../decomp.h"

GAME_FN(0x5aa480, CDECLCALL, uint32_t, Pick_IsConfirmed, (void)) {
    CALL(SetFlag_4182d0);
    return GAME_VAR(uint32_t, Input_Pressed) & 0x201;
}
