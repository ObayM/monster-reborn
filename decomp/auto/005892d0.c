#include "../types/events.h"

/* look for a kind of card in the player's deck; if it's there, show it arriving in the hand */
static uint32_t FusionSage_AddFromDeck(Effect *effect, uint32_t kind)
{
    uint32_t player = effect->player;
    if (CALL(CardBank_FindAndPost, player, kind) == 0) return 0;
    uint32_t word = effect->from;
    CALL(Event_Post, (word << 15) | EVENT_SHOW_HAND_CARD, kind, PLAYER_OF(player)->hand_count, 0);
    return 1;
}

/* Fusion Sage: add Polymerization from the deck to the hand */
GAME_FN(0x5892d0, CDECLCALL, uint16_t, Run_FusionSage, (Effect *effect)) {
    uint32_t step = Ask_RunStep;

    if (step == 0x64) {
        CALL(Event_Post, ((effect->from & 1) << 15) | EVENT_SHUFFLE_DECK, 0, 0, 0);
        return 1;
    }

    if (step != 0x80) return 0;

    if (FusionSage_AddFromDeck(effect, KIND_POLYMERIZATION)) return 100;
    if (FusionSage_AddFromDeck(effect, KIND_SUPER_POLYMERIZATION)) return 100;

    if (!IS_COMPUTER(effect->player))
        CALL(Dialog_SetText, 0x15);     /* "There are no cards to be added from your Deck." */
    return 100;
}
