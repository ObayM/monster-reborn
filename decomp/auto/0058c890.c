#include "../cards.h"

GAME_FN(0x58c890, CDECLCALL, uint16_t, Run_WindstormOfEtaqua, (uint8_t *card))
{
    if (card[4] & 4) return 0;
    uint32_t spared = CALL(Field_CountActiveBoth, 0x148);
    for (uint32_t i = 0; i < 5; i++) {
        uint32_t other = 1 - OWNER(card);
        uint8_t *there = PLACE(other, i);
        if (!ID(there) || !(there[6] & 2) || spared && there[6] & 1 && (uint16_t)CALL(Monster_Race, other, i) == 1) continue;
        CALL(Effect_SwitchPosition, card, 1 - OWNER(card), i, 0, 0);
    }
    return 0;
}
