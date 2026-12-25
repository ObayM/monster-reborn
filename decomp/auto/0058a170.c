#include "../types/duel.h"

/* Graverobber: move the targeted card from the graveyard to the other player's hand, and mark it as played */
GAME_FN(0x58a170, CDECLCALL, uint16_t, Run_Graverobber, (Effect *effect)) {
    if (!effect->negated && effect->target_count == 2) {
        Card card;
        card.word = (uint32_t)effect->targets[0] | (uint32_t)effect->targets[1] << 16;

        if (CALL(Grave_ToOpponentsHand, effect, 1 - effect->player, &card) != 0) {
            uint32_t mark = Card_Serial(card.word) << 8 | LINK_MARK;
            CALL(Player_AddMark, effect->player, effect->id, mark);
        }
    }
    return 0;
}
