#include "../decomp.h"

GAME_FN(0x5beed0, CDECLCALL, uint32_t, Cursor_IsOnCard, (void)) {
    return FIELD(uint8_t, Duel_Pointer, 4);
}
