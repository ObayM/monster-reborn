#include "../decomp.h"

GAME_FN(0x5bf9a0, CDECLCALL, void, Dialog_SetKind, (uint32_t a, uint32_t b)) {
    Dialog_Kind = a;
    Dialog_Param = b;
}
