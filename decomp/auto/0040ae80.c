#include "../cards.h"

/* shuffles a pile of cards: flips it over with a sound, then waits until no card view is moving any more */
GAME_FN(0x40ae80, CDECLCALL, uint32_t, Command_ShuffleCardPile, (void)) {
    uint32_t player = (uint16_t)Event_Current >> 15;
    CALL(Card_FromKind, Event_Arg1);
    uint32_t state = STEP;
    if (state == 0) {
        uint32_t pile = CALL(CardViews_GetPile, player, Event_Arg2 & 0xffff);
        if (pile != 0) {
            CALL(Sound_PlayMenu, 6);
            CALL(Pile_StartFlip, pile);
        }
        NEXT_STEP();
        return Command_State;
    }
    if (state != 1) return state - 1;
    uint32_t moving = CALL(CardViews_AnyMoving, Duel_CardViews);
    if ((uint8_t)moving != 0) return moving;
    END_COMMAND();
    return Command_State;
}
