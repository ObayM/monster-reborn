#include "../decomp.h"

GAME_FN(0x5bf300, CDECLCALL, uint32_t, Cursor_FindNearest, (uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)) {
    return CALL(Pointer_FindNearest, GAME_VAR(uint32_t, Duel_Pointer), a1, a2, a3, a4, a5);
}
