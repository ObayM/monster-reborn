#include "../decomp.h"

/* advance the 7-bit phase field in the 16-bit state word at 0xa5508e */
static uint16_t bump_state_5508e(uint16_t v) {
    uint32_t t = ((uint32_t)v & 0xffe0u) + 0x20u;
    t ^= (uint32_t)v;
    t &= 0xfe0u;
    return (uint16_t)(v ^ (uint16_t)t);
}

/* steps the 0xa5508e phase state machine, touching 0xa55080/0xa55084/0xa558b4 */
GAME_FN(0x5ad210, THISCALL, uint32_t, StateStep_5ad210, (uint32_t self)) {
    uint16_t cx = GAME_VAR(uint16_t, 0xa5508e);
    uint32_t phase = ((uint32_t)cx >> 5) & 0x7fu;

    if (phase != 0) {
        if (phase == 1) {
            uint32_t eax = (uint32_t)GAME_VAR(uint8_t, 0xa558b4) & 1u;
            uint32_t edx = GAME_VAR(uint32_t, 0xa55080);
            edx &= 0xffff7fffu;                /* and dh,0x7f -> clear bit 15 */
            eax <<= 15;
            eax |= edx;
            GAME_VAR(uint32_t, 0xa55080) = eax;
            if ((eax & 0x8000u) == 0) {
                eax |= 0x4000u;                /* or ah,0x40 */
                GAME_VAR(uint32_t, 0xa55080) = eax;
            }
            cx = bump_state_5508e(cx);
            GAME_VAR(uint16_t, 0xa5508e) = cx;
            return CALL(StateMachine_Step_5acf10, (self & 0xffff0000u) | (uint32_t)cx);
        }
        return CALL(StateMachine_Step_5acf10, (self & 0xffff0000u) | (uint32_t)cx);
    }

    {
        uint32_t val = GAME_VAR(uint32_t, 0xa55080);
        uint32_t esi = val & 1u;
        uint32_t edx = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3u;
        edx >>= (esi & 31u);

        if (edx & 1u) {
            uint32_t bit14 = (val >> 14) & 1u;
            uint16_t res = (uint16_t)CALL(sub_5ae270, esi,
                                               (uint32_t)GAME_VAR(uint16_t, 0xa55084) & 0xffffu,
                                               bit14, 0);
            GAME_VAR(uint16_t, 0xa558b4) = res;
            GAME_VAR(uint16_t, 0xa5508e) = bump_state_5508e(GAME_VAR(uint16_t, 0xa5508e));
            return 0;
        } else {
            uint32_t id, v, ecx, arg;
            CALL(sub_5bf800, 0xf7u);
            id = CALL(Card_GetId, (uint32_t)GAME_VAR(uint16_t, 0xa55084));
            v = GAME_VAR(uint32_t, 0xa55080);
            ecx = ((~v) >> 14) & 1u;
            ecx <<= 16;
            arg = (id & 0xffffu) | ecx;
            CALL(SetGlobalPair_5bf9a0, 6u, arg);
            GAME_VAR(uint16_t, 0xa5508e) = bump_state_5508e(GAME_VAR(uint16_t, 0xa5508e));
            return 0;
        }
    }
}
