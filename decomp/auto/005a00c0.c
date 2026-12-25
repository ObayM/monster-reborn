#include "../types/duel.h"

/* Fills the menu with what can be done to the card under the cursor, and opens it if there is anything */
GAME_FN(0x5a00c0, CDECLCALL, uint32_t, Menu_FillForCursor, (void)) {
    uint32_t place = Cursor_Place;
    uint16_t card = (uint16_t)CALL(Cursor_GetCard);
    if (place > PLACE_BANISHED) return 0;
    if (place == PLACE_MONSTER || place == PLACE_SPELL || place == PLACE_FIELD || place == PLACE_HAND) {
        if (card == 0) return 0;
    } else if (place < PLACE_FUSION) {
        return 0;
    }
    Menu_Cursor &= 0xff00;
    uint16_t actions = (uint16_t)CALL(Menu_ActionsAtCursor);
    uint8_t state = GAME_VAR(uint8_t, ADDR(Menu_State));
    uint32_t open = ((actions != 0) ? 1u : 0u) ^ state;
    Menu_Actions = actions;
    open &= 1;
    Menu_State ^= (uint16_t)open;
    return GAME_VAR(uint32_t, ADDR(Menu_State)) & 1;
}
