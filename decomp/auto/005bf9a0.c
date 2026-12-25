#include "../decomp.h"

GAME_FN(0x5bf9a0, CDECLCALL, void, Dialog_SetKind, (uint32_t a, uint32_t b)) {
    GAME_VAR(uint32_t, Dialog_Kind) = a;
    GAME_VAR(uint32_t, Dialog_Param) = b;
}
