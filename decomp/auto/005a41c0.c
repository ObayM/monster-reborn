#include "../decomp.h"

/* advances the global phase word at Duel_TurnStep and dispatches the per-phase game actions */
static void State_Advance_5a41c0(void)
{
    uint16_t w = GAME_VAR(uint16_t, Duel_TurnStep);
    uint32_t hi = (uint32_t)(w & 0xff00);
    uint32_t lo = (uint32_t)(w & 0xff);
    uint32_t nw = (hi + 0x100u) ^ lo;
    GAME_VAR(uint16_t, Duel_TurnStep) = (uint16_t)nw;
}

GAME_FN(0x5a41c0, CDECLCALL, uint32_t, DrawPhase_Run, (void))
{
    uint32_t a = GAME_VAR(uint32_t, Duel_Phase) & 1u;
    uint32_t state = (uint32_t)GAME_VAR(uint16_t, Duel_TurnStep);
    uint32_t phase = state >> 8;

    if (phase > 3u)
        return 1u;

    switch (phase) {
    case 0: {
        uint32_t val = *(uint32_t *)(Player_State + (a & 1u) * 0xd44u);
        if ((val & 2u) != 0 || (val & 0x800000u) != 0) {
            CALL(Player_ChangeFlag, a, 1u, 0u);
            return 1u;
        }
        {
            uint32_t mask = (a != 0 ? 0x8000u : 0u) | 0x50u;
            CALL(Event_Post, mask, 0u, 0u, 0u);
        }
        State_Advance_5a41c0();
        return 0u;
    }
    case 1: {
        int32_t res = (int32_t)CALL(Player_FindMark, a, 0x520u);
        uint32_t b;
        uint32_t cnt;
        if (res < 0) {
            State_Advance_5a41c0();
            return 0u;
        }
        b = (uint32_t)*(uint8_t *)(Player_MarkValue + 2u * (uint32_t)res + 0xd44u * (a & 1u));
        if ((b & 1u) != a) {
            State_Advance_5a41c0();
            return 0u;
        }
        cnt = (uint32_t)GAME_VAR(uint16_t, Duel_Turn);
        if ((int32_t)cnt < (int32_t)(b >> 1)) {
            State_Advance_5a41c0();
            return 0u;
        }
        (void)CALL(Player_DropMark, 0u, 0x520u, 0u);
        (void)CALL(Player_DropMark, 1u, 0x520u, 0u);
        return 0u;
    }
    case 2:
        (void)CALL(Player_Draw, a, 1u);
        State_Advance_5a41c0();
        return 0u;
    case 3:
        (void)CALL(Trigger_Post, a, 1u, 0u);
        State_Advance_5a41c0();
        return 0u;
    }
    return 1u;
}
