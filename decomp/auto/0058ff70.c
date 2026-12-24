#include "../decomp.h"

/* 5747e0 from the card's place to its target */
GAME_FN(0x58ff70, CDECLCALL, uint16_t, Effect_58ff70, (uint8_t *card))
{
    uint32_t place = FIELD(uint16_t, card, 2);
    if ((GAME_VAR(uint32_t, 0xa55d74 + (place & 1) * 0xd44 + (place >> 1 & 0x1f) * 0x90) & 0xfff) != FIELD(uint16_t, card, 0)) return 0;
    if (!CALL_CDECL(0x583470, card, 0, 0)) return 0;
    uint32_t target = CALL_CDECL(0x583440, card, 0);
    if (!CALL_CDECL(0x57c060, card, target & 0xffff)) return 0;
    place = FIELD(uint16_t, card, 2);
    CALL_CDECL(0x5747e0, place & 1, (place >> 1 & 0x1f) << 8 | (place & 1), target, 2);
    return 0;
}
