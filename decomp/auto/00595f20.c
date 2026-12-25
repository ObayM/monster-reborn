#include "../cards.h"

/* names a card: first monster, spell or trap, then which. The computer names one from the opponent's deck */
GAME_FN(0x595f20, CDECLCALL, uint32_t, Ask_595f20, (uint8_t *card))
{
    switch (ASKED) {
    case 0:
        if (COMPUTER(OWNER(card))) {
            uint32_t other = -1 - OWNER(card) & 1, count = COUNT(other, 4) & 0xff;
            ANSWER = count ? GAME_VAR(uint16_t, Player_Hand + other * SIDE + CALL(Rand_Range, count) * 4) & 0xfff : CALL(Card_FromKind, 0x3f0);
            GAME_VAR(uint16_t, Ask_TargetStep) = (GAME_VAR(uint16_t, Ask_TargetStep) & 0xff05) | 5;
            return 0;
        }
        FIELD(uint16_t, card, 4) &= 0x1fff;
        SHOW(0x91);
        break;
    case 1:
        SHOW(0x104);
        YES_OR_NO(3, -1);
        break;
    case 2:
        if (!ANSWER) { SHOW(0x105); YES_OR_NO(3, -1); break; }
        if (ANSWER == 1) FIELD(uint16_t, card, 6) = 0x2d;
        if (ANSWER == 2) FIELD(uint16_t, card, 6) = 0x2e;
        ASK_STEP(ASKED + 2);
        return 0;
    case 3:
        if (ANSWER == 0) FIELD(uint16_t, card, 6) = 0x2a;
        if (ANSWER == 1) FIELD(uint16_t, card, 6) = 0x2b;
        if (ANSWER == 2) FIELD(uint16_t, card, 6) = 0x2c;
        break;
    case 4:
        CALL(Selection_Open, OWNER(card), FIELD(uint16_t, card, 6), KIND(EFFECT_ID(card)), 0);
        break;
    case 5:
        FIELD(uint16_t, card, 4) &= 0x1fff;
        CALL(sub_592a50, card, ANSWER);
        CALL(Event_Post_Flag, OWNER(card), FIELD(uint16_t, card, 6), (EFFECT_AT(card) >> 1 & 0x1f) << 8 | OWNER(card), 9);
        break;
    case 6: CALL(Question_YesNoAbout, 1 - OWNER(card), 0x48a, ANSWER);
    default: return 1;
    }
    ASK_STEP(ASKED + 1);
    return 0;
}
