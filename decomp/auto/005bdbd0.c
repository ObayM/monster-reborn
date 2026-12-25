#include "../decomp.h"

/* with place 0 the third number is a zone: 5 to 9 mean the spell zone, 10 the field spell */
GAME_FN(0x5bdbd0, CDECLCALL, uint32_t, Cursor_Set, (uint32_t player, int32_t place, int32_t index)) {
    Cursor_WantedPlayer = player;
    Cursor_WantedPlace = place;
    Cursor_WantedIndex = index;
    if (place == 0) {
        if (index == 10) {
            Cursor_WantedPlace = index;
            Cursor_WantedIndex = place;
            return CALL(Cursor_MovePointer, player, place, index);
        }
        if (index >= 5) {
            Cursor_WantedIndex = index - 5;
            Cursor_WantedPlace = 5;
        }
    }
    return CALL(Cursor_MovePointer, player, place, index);
}
