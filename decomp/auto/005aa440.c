#include "../types/cursor.h"

/* whether the player clicked a card the mask allows */
GAME_FN(0x5aa440, CDECLCALL, uint32_t, Pick_ClickedOn, (uint32_t mask)) {
    if (CALL(Cursor_IsOnCard) != 0 && CALL(Place_MatchesMask, CURSOR.now.player, CURSOR.now.place, CURSOR.now.index, mask) != 0)
        return 1;
    return 0;
}
