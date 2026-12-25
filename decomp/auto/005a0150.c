#include "../types/duel.h"

/* what may be done with the card under the cursor */
GAME_FN(0x5a0150, CDECLCALL, uint32_t, Menu_ActionsForCard, (uint32_t card)) {
    uint32_t mode = Cursor_Place;
    if (mode > 0xf) {
        return mode & 0xffff0000u;
    }
    switch (mode) {
    case PLACE_MONSTER:
        if ((uint16_t)card == 0) return card;
        return CALL(Monster_GetActions, card, Cursor_Player, Cursor_Index);
    case PLACE_SPELL:
        if ((uint16_t)card == 0) return card;
        return CALL(Spell_GetActions, card, Cursor_Player, Cursor_Index);
    case PLACE_FIELD:
        if ((uint16_t)card == 0) return card;
        return CALL(Spell_GetActions, card, Cursor_Player, 5);
    case PLACE_HAND:
        if ((uint16_t)card == 0) return card;
        return CALL(Hand_GetActions, card, Cursor_Player, Cursor_Index);
    case PLACE_FUSION:
    case PLACE_DECK:
    case PLACE_GRAVE:
    case PLACE_BANISHED: {
        uint32_t actions = CALL(Menu_CanViewPile, Cursor_Player, Cursor_Place);
        actions |= CALL(Menu_CanUsePile, 0, Cursor_Player, Cursor_Place);
        uint32_t extra = SEATS.viewer;
        if (Cursor_Player == extra && Cursor_Place == PLACE_DECK) {
            if ((uint16_t)actions != 0) {
                actions |= 0x100;
            } else {
                extra = CALL(Pick_IsConfirmed);
                if (extra != 0) actions |= 0x100;
            }
        }
        return (extra & 0xffff0000u) | (actions & 0xffffu);
    }
    default:
        return 0;
    }
}
