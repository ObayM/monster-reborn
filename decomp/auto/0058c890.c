#include "../cards.h"

/* destroys the opponent's face-up monsters. With card 0x148 on the table those of kind 1 in attack position stay */
GAME_FN(0x58c890, CDECLCALL, uint16_t, Effect_58c890, (uint8_t *card))
{
    if (card[4] & 4) return 0;
    uint32_t spared = CALL_CDECL(0x5699c0, 0x148);
    for (uint32_t i = 0; i < 5; i++) {
        uint32_t other = 1 - OWNER(card);
        uint8_t *there = PLACE(other, i);
        if (!ID(there) || !(there[6] & 2) || spared && there[6] & 1 && (uint16_t)CALL_CDECL(0x56f6d0, other, i) == 1) continue;
        CALL_CDECL(0x5751e0, card, 1 - OWNER(card), i, 0, 0);
    }
    return 0;
}
