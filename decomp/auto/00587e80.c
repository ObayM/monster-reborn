#include "../cards.h"

GAME_FN(0x587e80, CDECLCALL, uint16_t, Run_LightforceSword, (uint8_t *card))
{
    if (card[4] & 4) return 0;
    switch (GAME_VAR(uint8_t, Ask_RunStep)) {
    case 0x80:
        if (!GAME_VAR(uint8_t, Player_HandCount + (1 - OWNER(card)) * SIDE)) return 0;
        CALL(Question_RandomHandCard, 1 - OWNER(card), 0);
        return 0x7f;
    case 0x7f: {
        uint32_t *picked = (uint32_t *)CALL(Card_At, 1 - OWNER(card), 0xb, GAME_VAR(uint16_t, Question_Result));
        uint32_t until = 6 + (TURN_OF != 1 - OWNER(card));
        CALL(Player_AddMark, 1 - OWNER(card), EFFECT_ID(card), SERIAL(*picked) << 8 | until << 4 | 3);
        CALL(Card_Banish, 1 - OWNER(card), picked, 0x81);
    }
    }
    return 0;
}
