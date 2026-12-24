#include "../cards.h"

/* destroys every monster that's face up and of kind 1, then every face-up card 0x148 */
GAME_FN(0x583be0, CDECLCALL, uint16_t, Effect_583be0, (uint8_t *card))
{
    if (card[4] & 4) return 0;
    switch (GAME_VAR(uint8_t, 0xa55c8a)) {
    case 0x80: {
        uint32_t places = 0;
        for (uint32_t player = 0; player < 2; player++)
            for (uint32_t i = 5; i < 10; i++) if (KIND(ID(PLACE(player, i))) == 0x148 && PLACE(player, i)[6] & 2) places |= 1u << (player * 16 + i);
        CALL_CDECL(0x576940, card, places);
        return places ? 0x7f : 1;
    }
    case 0x7f:
        for (uint32_t player = 0; player < 2; player++)
            for (uint32_t i = 0; i < 5; i++) if (ID(PLACE(player, i)) && (PLACE(player, i)[6] & 3) == 3 && (uint16_t)CALL_CDECL(0x56f6d0, player, i) == 1) CALL_CDECL(0x5751e0, card, player, i, 0, 0);
        return 1;
    }
    return 0;
}
