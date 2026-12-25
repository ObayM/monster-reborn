#include "../types/duel.h"

/* Tributes a monster on the table, or drops the mark of a card taken back from the graveyard */
GAME_FN(0x57ce10, CDECLCALL, uint32_t, Cost_TakeBackFromGrave, (Effect *effect)) {
    if (effect->part != 2) {
        CALL(Place_Tribute, effect->player, effect->place);
        return 1;
    }

    uint16_t kind = (uint16_t)CALL(Card_Kind, effect->id);
    CALL(Player_DropMark, effect->player, kind, 0);
    return 1;
}
