#include "../decomp.h"

static uint16_t AdvanceState_5ac870(uint16_t old)
{
    uint32_t t = ((uint32_t)old & 0xffe0u) + 0x20u;
    uint32_t d = (t ^ (uint32_t)old) & 0xfe0u;
    return (uint16_t)((uint32_t)old ^ d);
}

/* asks for the position first */
GAME_FN(0x5ac870, THISCALL, uint32_t, Summon_StepNormalAsk, (uint32_t self))
{
    uint16_t state_word = GAME_VAR(uint16_t, Summon_State);
    uint32_t state = ((uint32_t)state_word >> 5) & 0x7fu;

    if (state == 0) {
        uint32_t v80 = GAME_VAR(uint32_t, Summon_Target);
        uint32_t sel = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3u;
        sel >>= (v80 & 1u);

        if (sel & 1u) {
            uint32_t arg1 = v80 & 1u;
            uint32_t arg3 = (v80 >> 14) & 1u;
            uint32_t arg2 = GAME_VAR(uint32_t, Summon_Card) & 0xffffu;
            uint32_t r = CALL(Cpu_PickSummonPosition, arg1, arg2, arg3, 0u);
            GAME_VAR(uint16_t, Dialog_Answer) = (uint16_t)r;
        } else {
            CALL(Dialog_SetText, 0xf7u);
            uint32_t arg = (uint32_t)GAME_VAR(uint16_t, Summon_Card);
            uint32_t id = CALL(Card_Kind, arg) & 0xffffu;
            uint32_t now80 = GAME_VAR(uint32_t, Summon_Target);
            uint32_t high = ((~now80) >> 14) & 1u;
            uint32_t pair_val = id | (high << 16);
            CALL(Dialog_SetKind, 6u, pair_val);
        }

        GAME_VAR(uint16_t, Summon_State) =
            AdvanceState_5ac870(GAME_VAR(uint16_t, Summon_State));
        return 0;
    }

    if (state == 1) {
        uint32_t src = (uint32_t)GAME_VAR(uint8_t, Dialog_Answer) & 1u;
        uint32_t old80 = GAME_VAR(uint32_t, Summon_Target);
        uint32_t ecx_val = old80 & 0xffff7fffu;
        uint32_t new80 = ecx_val | (src << 15);

        GAME_VAR(uint32_t, Summon_Target) = new80;
        if ((new80 & 0x8000u) == 0) {
            new80 |= 0x4000u;
            GAME_VAR(uint32_t, Summon_Target) = new80;
        }

        return CALL(Summon_StepNormal, ecx_val);
    }

    return CALL(Summon_StepNormal, self);
}
