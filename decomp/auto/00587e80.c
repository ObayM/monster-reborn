#include "../cards.h"

/* Lightforce Sword: take a card of the other player's hand and keep it out of play, face down, for a few turns */
GAME_FN(0x587e80, CDECLCALL, uint16_t, Run_LightforceSword, (uint8_t *card))
{
    if (((Effect *)card)->negated) return 0;

    switch (Ask_RunStep) {
    case 0x80:  /* pick a random card of the other player's hand */
        if (!PLAYER_OF(1 - OWNER(card))->hand_count) return 0;
        CALL(Question_RandomHandCard, 1 - OWNER(card), 0);
        return 0x7f;

    case 0x7f: {  /* banish it and mark until when it comes back */
        Card *picked = (Card *)CALL(Card_At, 1 - OWNER(card), PLACE_HAND, Question_Result);
        uint32_t until = 6 + (TURN_OF != 1 - OWNER(card));
        CALL(Player_AddMark, 1 - OWNER(card), EFFECT_ID(card), SERIAL(picked->word) << 8 | until << 4 | 3);
        CALL(Card_Banish, 1 - OWNER(card), picked, 0x81);
        break;
    }
    }
    return 0;
}
