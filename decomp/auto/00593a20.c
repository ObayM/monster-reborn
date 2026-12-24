#include "../cards.h"

/* asks for the monster the card should go to (the computer takes 5b3fa0's pick) */
GAME_FN(0x593a20, CDECLCALL, uint32_t, Ask_593a20, (uint8_t *card, uint32_t b))
{
    if ((EFFECT_AT(card) & 0x3000) == 0x2000 || !CALL_CDECL(0x59dca0, card)) return 1;
    if (COMPUTER(OWNER(card))) return CALL_CDECL(0x5b3fa0, card, b, 300);
    if (!ASKED) {
        if (KIND(EFFECT_ID(card)) == 0x4e9) SHOW_NAME(0x100, 0x43, CALL_CDECL(0x402460, 0x4ea)); else SHOW(0x65);
        FIELD(uint16_t, card, 4) &= 0x1fff;
        ASK_STEP(ASKED + 1);
        return 0;
    }
    if (CANCELLED) { ASK_STEP(ASKED - 1); return 0; }
    CALL_CDECL(0x5929d0);
    if (!CALL_CDECL(0x5aa440, 0xe000e0)) return 0;
    uint32_t i = GAME_VAR(uint32_t, 0xa55048) + GAME_VAR(uint32_t, 0xa5504c), player = GAME_VAR(uint32_t, 0xa55044);
    if (!CALL_CDECL(0x57a470, card, (i & 0xff) << 8 | (player & 0xff))) return 0;
    return CALL_CDECL(0x592b00, card, player, i) != 0;
}
