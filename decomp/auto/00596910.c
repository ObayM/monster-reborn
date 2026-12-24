#include "../cards.h"

/* asks whether to use the card and on which monster; -1 is no */
GAME_FN(0x596910, CDECLCALL, int, Ask_596910, (uint8_t *card))
{
    int player, i;
    switch (ASKED) {
    case 0:
        FIELD(uint16_t, card, 4) &= 0x1fff;
        if (!CALL_CDECL(0x59dca0, card)) return -1;
        if (COMPUTER(OWNER(card))) {
            player = (KIND(EFFECT_ID(card)) == 0x4db) ^ OWNER(card);
            i = CALL_CDECL(0x5b0090, OWNER(card), player, -1, 1, 0);
            if (i < 0 || !CALL_CDECL(0x59dc50, card, player, i)) i = CALL_CDECL(0x5b0090, OWNER(card), player, i, 1, 0);
            if (i >= 0 && CALL_CDECL(0x59dc50, card, player, i)) { CALL_CDECL(0x592a90, card, player, i); return 1; }
        }
        switch (KIND(EFFECT_ID(card))) {
        case 0x4db:
            if (COMPUTER(OWNER(card))) ANSWER = 1;
            else { SHOW_NAME(0x100, 0xe2, EFFECT_ID(card)); YES_OR_NO(1, 0); }
            break;
        case 0x525: case 0x5f2:
            if (!COMPUTER(OWNER(card))) SHOW(0xf);
            ANSWER = 1;
        }
        ASK_STEP(ASKED + 1);
        return 0;
    case 1:
        if (!ANSWER) return -1;
        if (COMPUTER(OWNER(card))) {
            player = CALL_CDECL(0x5bddb0, 2);
            i = CALL_CDECL(0x5bddb0, 5);
        } else {
            CALL_CDECL(0x5929d0);
            if (CANCELLED) { ASK_STEP(ASKED - 1); return 0; }
            if (!CALL_CDECL(0x5beed0)) return 0;
            player = GAME_VAR(int, 0xa55044);
            i = GAME_VAR(int, 0xa5504c);
        }
        return CALL_CDECL(0x59dc50, card, player, i) && CALL_CDECL(0x592b00, card, player, i);
    }
    return 1;
}
