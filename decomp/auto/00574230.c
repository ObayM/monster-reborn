#include "../cards.h"

/* clears the flags that only last until the turn ends */
GAME_FN(0x574230, CDECLCALL, uint32_t, Command_ClearTurnFlags, (void)) {
    CALL(Duel_PlayTurnCue, PLAYER);
    for (uint32_t player = 0; player < 2; player++)
        for (uint32_t i = 0; i < 12; i++)
            PLACE_OF(player, i)->state &= 0xffff;
    DUEL.flags &= 0xffff;
    for (uint32_t player = 0; player < 2; player++) {
        Player *side = &PLAYERS[player];
        for (int i = 0; i < side->hand_count; i++) side->hand[i].word &= ~0xe00000u;
        for (int i = 0; i < side->deck_count; i++) side->deck[i].word &= ~0xe00000u;
        for (int i = 0; i < side->fusion_count; i++) side->fusion[i].word &= ~0xe00000u;
        for (int i = 0; i < side->grave_count; i++) side->grave[i].word &= ~0xe00000u;
        for (int i = 0; i < side->banished_count; i++) side->banished[i].word &= ~0xe00000u;
    }
    CALL(Field_CountDownMarks);
    return END_COMMAND();
}
