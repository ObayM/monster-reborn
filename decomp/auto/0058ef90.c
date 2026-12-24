#include "../decomp.h"

/* sends a monster away with 577a60, then a card per level or so from its owner; returns the next step, 0 when done */
GAME_FN(0x58ef90, CDECLCALL, uint16_t, Effect_58ef90, (uint8_t *card)) {
#define PLAYER (card[2] & 1)
    if (card[4] & 4) return 0;
    uint32_t state = GAME_VAR(uint16_t, 0xa55c8a);
    switch (state & 0xff) {
    case 0x80: {
        if (CALL_CDECL(0x583470, card, 0, 0) == 0) return 0;
        uint32_t target = CALL_CDECL(0x583440, card, 0), player = target & 0xff, place = target >> 8 & 0xff;
        if (CALL_CDECL(0x583510, card, player, place) == 0 || CALL_CDECL(0x577a60, card, player, place) == 0) return 0;
        GAME_VAR(uint16_t, 0xa55c8c) &= 0xff00;
        GAME_VAR(uint16_t, 0xa55c8a) = GAME_VAR(uint8_t, 0xa55d68 + PLAYER * 0xd44) << 8 | GAME_VAR(uint8_t, 0xa55c8a);
        return 0x7f;
    }
    case 0x7f: {
        uint32_t player = PLAYER;
        if (GAME_VAR(uint8_t, 0xa55d68 + player * 0xd44) == 0) return 0x7e;
        if ((GAME_VAR(uint32_t, 0xa56434 + player * 0xd44) >> 12 & 1) != player)
            GAME_VAR(uint16_t, 0xa55c8c) = (GAME_VAR(uint16_t, 0xa55c8c) & 0xff01) | 1;
        CALL_CDECL(0x5758a0, PLAYER, 0, 1);
        return 0x7f;
    }
    case 0x7e:
        CALL_CDECL(0x5b9170, (FIELD(uint16_t, card, 2) & 1) << 15 | 0x60, 1, 0, 0);
        if (GAME_VAR(uint8_t, 0xa55c8c) != 0) CALL_CDECL(0x5b9170, (PLAYER ^ 1) << 15 | 0x60, 1, 0, 0);
        return 0x7d;
    case 0x7d:
        CALL_CDECL(0x578b60, PLAYER, state >> 8);
        return 0x7c;
    }
    return 0;
}
