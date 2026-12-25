#include "../decomp.h"

GAME_FN(0x5beed0, CDECLCALL, uint32_t, Cursor_IsOnCard, (void)) {
    uint8_t *p = (uint8_t *)GAME_VAR(uint32_t, Duel_Pointer);
    return p[4];
}
