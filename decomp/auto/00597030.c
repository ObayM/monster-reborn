#include "../cards.h"

/* finds the monster that card 0x53c is about and asks whether to use it; -1 is no */
GAME_FN(0x597030, CDECLCALL, int, Ask_597030, (uint8_t *card))
{
    if (ASKED == 1) return ANSWER ? 1 : -1;
    if (ASKED) return 1;
    uint32_t player = OWNER(card);
    FIELD(uint16_t, card, 4) &= 0x1fff;
    int k = CALL_CDECL(0x5709f0, player, 0x53c);
    if (k < 0) return -1;
    uint32_t which = GAME_VAR(uint8_t, 0xa563f1 + OWNER(card) * SIDE + k * 2), at = CALL_CDECL(0x5687d0, which);
    uint32_t id = *(uint32_t *)CALL_CDECL(0x5700f0, at & 0xff, at >> 8 & 0xff, at >> 16) & 0xfff;
    CALL_CDECL(0x592a50, card, which);
    CALL_CDECL(0x5797c0, OWNER(card), KIND(EFFECT_ID(card)), 0);
    if (COMPUTER(OWNER(card))) ANSWER = 1;
    else { SHOW_NAME(0x100, 0xd, id); YES_OR_NO(1, 0); }
    ASK_STEP(ASKED + 1);
    return 0;
}
