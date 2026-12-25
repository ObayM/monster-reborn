#include "../decomp.h"

/* whether the player clicked a card the mask allows */
GAME_FN(0x5aa440, CDECLCALL, uint32_t, Pick_ClickedOn, (uint32_t param_1)) {
    if (CALL(Cursor_IsOnCard) != 0) {
        uint32_t a = GAME_VAR(uint32_t, Cursor_Player);
        uint32_t b = GAME_VAR(uint32_t, Cursor_Place);
        uint32_t c = GAME_VAR(uint32_t, Cursor_Index);
        if (CALL(Place_MatchesMask, a, b, c, param_1) != 0) {
            return 1;
        }
    }
    return 0;
}
