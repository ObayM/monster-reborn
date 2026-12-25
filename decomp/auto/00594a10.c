#include "../cards.h"

/* Asks for the monster that was just summoned. */
GAME_FN(0x594a10, CDECLCALL, uint32_t, Ask_SummonedMonster, (Effect *effect, uint32_t link))
{
    if (COMPUTER(effect->player)) {
        if (!CALL(Cpu_AskTarget, effect, link, 0)) return 0;
    } else if (ASKED) {
        if (!CALL(Ask_PickTarget, effect, link)) return 0;
    } else {
        effect->target_count = 0;
        if ((int)CALL(Effect_CountTargets, effect) > 1) {
            SHOW(0x10f);
            ASK_STEP(ASKED + 1);
            return 0;
        }
        uint8_t spot = FIELD(uint8_t, effect, 0x11);
        CALL(Effect_AddTarget, effect, spot & 1, spot >> 1 & 0xf);
        spot = FIELD(uint8_t, effect, 0x11);
        CALL(Effect_PushTarget, effect, ID(PLACE(spot, spot >> 1 & 0xf)));
        return 1;
    }
    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    CALL(Effect_PushTarget, effect, ID(PLACE(target, target >> 8 & 0xff)));
    return 1;
}
