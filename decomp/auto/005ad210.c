#include "../decomp.h"

/* advance the 7-bit phase field in the 16-bit state word at Summon_State */
static uint16_t bump_state_5508e(uint16_t v) {
    uint32_t t = ((uint32_t)v & 0xffe0u) + 0x20u;
    t ^= (uint32_t)v;
    t &= 0xfe0u;
    return (uint16_t)(v ^ (uint16_t)t);
}

/* asks for the position first */
GAME_FN(0x5ad210, THISCALL, uint32_t, Summon_StepSpecialAsk, (uint32_t self)) {
    uint16_t cx = GAME_VAR(uint16_t, Summon_State);
    uint32_t phase = ((uint32_t)cx >> 5) & 0x7fu;

    if (phase != 0) {
        if (phase == 1) {
            uint32_t eax = (uint32_t)GAME_VAR(uint8_t, Dialog_Answer) & 1u;
            uint32_t edx = GAME_VAR(uint32_t, Summon_Target);
            edx &= 0xffff7fffu;                /* and dh,0x7f -> clear bit 15 */
            eax <<= 15;
            eax |= edx;
            GAME_VAR(uint32_t, Summon_Target) = eax;
            if ((eax & 0x8000u) == 0) {
                eax |= 0x4000u;                /* or ah,0x40 */
                GAME_VAR(uint32_t, Summon_Target) = eax;
            }
            cx = bump_state_5508e(cx);
            GAME_VAR(uint16_t, Summon_State) = cx;
            return CALL(Summon_StepSpecial, (self & 0xffff0000u) | (uint32_t)cx);
        }
        return CALL(Summon_StepSpecial, (self & 0xffff0000u) | (uint32_t)cx);
    }

    {
        uint32_t val = GAME_VAR(uint32_t, Summon_Target);
        uint32_t esi = val & 1u;
        uint32_t edx = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3u;
        edx >>= (esi & 31u);

        if (edx & 1u) {
            uint32_t bit14 = (val >> 14) & 1u;
            uint16_t res = (uint16_t)CALL(Cpu_PickSummonPosition, esi,
                                               (uint32_t)GAME_VAR(uint16_t, Summon_Card) & 0xffffu,
                                               bit14, 0);
            GAME_VAR(uint16_t, Dialog_Answer) = res;
            GAME_VAR(uint16_t, Summon_State) = bump_state_5508e(GAME_VAR(uint16_t, Summon_State));
            return 0;
        } else {
            uint32_t id, v, ecx, arg;
            CALL(Dialog_SetText, 0xf7u);
            id = CALL(Card_Kind, (uint32_t)GAME_VAR(uint16_t, Summon_Card));
            v = GAME_VAR(uint32_t, Summon_Target);
            ecx = ((~v) >> 14) & 1u;
            ecx <<= 16;
            arg = (id & 0xffffu) | ecx;
            CALL(Dialog_SetKind, 6u, arg);
            GAME_VAR(uint16_t, Summon_State) = bump_state_5508e(GAME_VAR(uint16_t, Summon_State));
            return 0;
        }
    }
}
