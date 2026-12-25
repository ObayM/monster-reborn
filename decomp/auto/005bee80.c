#include "../decomp.h"

GAME_FN(0x5bee80, CDECLCALL, void, Cursor_MovePointer, (uint32_t a, uint32_t b, uint32_t c)) {
    if (FIELD(uint8_t, GAME_VAR(uint32_t, 0x5f2fb8), 0x1068) != 0) {
        CALL(Pointer_MoveTo, GAME_VAR(uint32_t, Duel_Pointer), a, b, c);
    }
}
