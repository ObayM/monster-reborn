#include "../cards.h"

/* Lightforce Sword: take a card of the other player's hand and keep it out of play, face down, for a few turns */
GAME_FN(0x587e80, CDECLCALL, uint16_t, Run_LightforceSword, (Effect *effect))
{
    if (effect->negated) return 0;

    switch (Ask_RunStep) {
    case 0x80:  /* pick a random card of the other player's hand */
        if (!PLAYER_OF(1 - effect->player)->hand_count) return 0;
        CALL(Question_RandomHandCard, 1 - effect->player, 0);
        return 0x7f;

    case 0x7f: {  /* banish it and mark until when it comes back */
        Card *picked = (Card *)CALL(Card_At, 1 - effect->player, PLACE_HAND, Question_Result);
        uint32_t turns_left = 6 + (TURN_OF != 1 - effect->player);
        CALL(Player_AddMark, 1 - effect->player, effect->id, SERIAL(picked->word) << 8 | turns_left << 4 | LINK_MARK);
        CALL(Card_Banish, 1 - effect->player, picked, 0x81);
        break;
    }
    }
    return 0;
}
