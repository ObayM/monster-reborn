#include "../cards.h"

GAME_FN(0x584de0, CDECLCALL, uint16_t, Run_GainThousand, (uint8_t *card))
{
    if (card[4] & 4) return 0;
    switch (KIND(EFFECT_ID(card))) {
    case 0x523:
        CALL(Player_GainLife, OWNER(card), 1000);
        CALL(Player_GainLife, 1 - OWNER(card), 1000);
        break;
    case 0x5a2: CALL(Player_GainLife, OWNER(card), 1000);
    }
    return 0;
}
