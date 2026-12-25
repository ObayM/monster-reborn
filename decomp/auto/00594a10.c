#include "../cards.h"

GAME_FN(0x594a10, CDECLCALL, uint32_t, Ask_SummonedMonster, (uint8_t *card, uint32_t link))
{
    if (COMPUTER(OWNER(card))) {
        if (!CALL(Cpu_AskTarget, card, link, 0)) return 0;
    } else if (ASKED) {
        if (!CALL(Ask_PickTarget, card, link)) return 0;
    } else {
        FIELD(uint16_t, card, 4) &= 0x1fff;
        if ((int)CALL(Effect_CountTargets, card) > 1) { SHOW(0x10f); ASK_STEP(ASKED + 1); return 0; }
        CALL(Effect_AddTarget, card, card[0x11] & 1, card[0x11] >> 1 & 0xf);
        CALL(Effect_PushTarget, card, ID(PLACE(card[0x11], card[0x11] >> 1 & 0xf)));
        return 1;
    }
    uint32_t target = CALL(Effect_GetTarget, card, 0);
    CALL(Effect_PushTarget, card, ID(PLACE(target, target >> 8 & 0xff)));
    return 1;
}
