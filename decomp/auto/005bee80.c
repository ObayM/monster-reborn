#include "../decomp.h"

GAME_FN(0x5bee80, CDECLCALL, void, Cursor_MovePointer, (uint32_t x, uint32_t y, uint32_t param)) {
    if (FIELD(uint8_t, Game_Instance, 0x1068) != 0) {
        CALL(Pointer_MoveTo, Duel_Pointer, x, y, param);
    }
}
