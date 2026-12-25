#include "../types/events.h"

GAME_FN(0x58D970, CDECLCALL, uint32_t, Run_RedirectAttack, (Effect *effect)) {
    uint32_t step = Ask_RunStep;

    if (step == 0x7f)
        return CALL(Question_FinishFight, 1) & 0xffff0000u;

    if (step == 0x80) {
        if (effect->negated || !CALL(Effect_TargetIsThere, effect, 0, 0))
            return 0;

        uint32_t target = CALL(Effect_GetTarget, effect, 0);
        uint32_t r = CALL(Event_Post, effect->player ? EVENT_ATTACK : 0x8000 | EVENT_ATTACK,
                          FIELD(uint8_t, effect, 0x11),
                          (target & 0xffff0000u) | (target >> 8 & 0xffu), (target & 0xffu) + 1);
        return (r & 0xffff0000u) | 0x7f;
    }

    return (step - 0x80u) & 0xffff0000u;
}
