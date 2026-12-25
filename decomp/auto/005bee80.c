#include "../decomp.h"

GAME_FN(0x5bee80, CDECLCALL, void, Cursor_MovePointer, (uint32_t a, uint32_t b, uint32_t c)) {
    if (FIELD(uint8_t, (uint32_t)Game_Instance, 0x1068) != 0) {
        CALL(Pointer_MoveTo, Duel_Pointer, a, b, c);
    }
}
