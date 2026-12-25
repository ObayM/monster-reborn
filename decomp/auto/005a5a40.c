#include "../decomp.h"

/* advances the low byte of the state byte and increments the high byte */
static uint16_t advance_state_5a5a40(uint16_t s) {
    return (uint16_t)(((uint32_t)(s & 0xff00u) + 0x100u) ^ (uint32_t)(s & 0xffu));
}

/* main phases and battle of a player who isn't the computer */
GAME_FN(0x5a5a40, THISCALL, uint32_t, MainPhase_Run, (void *self)) {
    uint16_t s;
    uint32_t bit;
    switch (GAME_VAR(uint16_t, Duel_TurnStep) >> 8) {
    case 0: {
        uint32_t entry;
        uint16_t sel;
        bit = (uint32_t)GAME_VAR(uint16_t, Duel_Phase) & 1u;
        entry = bit ? GAME_VAR(uint32_t, 0xa57174) : GAME_VAR(uint32_t, Player_State);
        if (entry & 0x800000u) return 1;
        sel = GAME_VAR(uint16_t, Duel_Phase);
        CALL(Event_Post, ((uint32_t)(sel & 1u) << 15) | 0x52u, 0u, 0u, 0u);
        s = GAME_VAR(uint16_t, Duel_TurnStep);
        GAME_VAR(uint16_t, Menu_State) &= 0xfffc;
        GAME_VAR(uint16_t, Duel_TurnStep) = advance_state_5a5a40(s);
        return 0;
    }
    case 0x0a: {
        bit = (uint32_t)GAME_VAR(uint16_t, Duel_Phase) & 1u;
        if (CALL(Player_CanBattle, bit) != 0) {
            CALL(Dialog_SetText, 0xe5u);
            CALL(Dialog_SetKind, 3u, 2u);
            s = GAME_VAR(uint16_t, Duel_TurnStep);
            GAME_VAR(uint16_t, Duel_TurnStep) = (uint16_t)((s & 0xffu) | 0x1400u);
            return 0;
        }
        CALL(Dialog_SetText, 0xe6u);
        CALL(Dialog_SetKind, 1u, 0u);
        s = GAME_VAR(uint16_t, Duel_TurnStep);
        GAME_VAR(uint16_t, Duel_TurnStep) = advance_state_5a5a40(s);
        return 0;
    }
    case 0x0b: {
        if (GAME_VAR(uint16_t, Dialog_Answer) != 0) return 1;
        s = GAME_VAR(uint16_t, Duel_TurnStep);
        GAME_VAR(uint16_t, Duel_TurnStep) = (uint16_t)((s & 0xffu) | 0x0100u);
        return 0;
    }
    case 0x14: {
        uint16_t mode = GAME_VAR(uint16_t, Dialog_Answer);
        if (mode == 0) {
            GAME_VAR(uint16_t, Duel_ListState) &= 0x7fff;
            GAME_VAR(uint16_t, Duel_Phase) &= 0xff;
            s = GAME_VAR(uint16_t, Duel_TurnStep);
            GAME_VAR(uint16_t, Duel_TurnStep) = advance_state_5a5a40(s);
            return 0;
        }
        if (mode == 1) return 1;
        s = GAME_VAR(uint16_t, Duel_TurnStep);
        GAME_VAR(uint16_t, Duel_TurnStep) = (uint16_t)((s & 0xffu) | 0x0100u);
        return 0;
    }
    case 0x15: {
        uint16_t sel;
        uint32_t ecx_hi;
        bit = (uint32_t)GAME_VAR(uint16_t, Duel_Phase) & 1u;
        if (CALL(Battle_Run, bit) == 0) return 0;
        if (GAME_VAR(uint16_t, Duel_ListState) & 0x8000u) return 1;
        sel = GAME_VAR(uint16_t, Duel_Phase);
        ecx_hi = (uint32_t)self & 0xffff0000u;
        CALL(Event_Post, ecx_hi | ((uint32_t)(sel & 1u) << 15) | 0x54u, 0u, 0u, 0u);
        s = GAME_VAR(uint16_t, Duel_TurnStep);
        GAME_VAR(uint16_t, Duel_TurnStep) = (uint16_t)((s & 0xffu) | 0x0100u);
        return 0;
    }
    default: {
        uint32_t r;
        if (CALL(Menu_RunAtCursor) != 0) return 0;
        if (GAME_VAR(uint32_t, Input_Pressed) & 0x102u) {
            s = GAME_VAR(uint16_t, Duel_TurnStep);
            GAME_VAR(uint16_t, Duel_TurnStep) = (uint16_t)((s & 0xffu) | 0x0a00u);
        }
        r = CALL(Phase_GetClicked);
        if (r == 3) {
            CALL(Sound_PlayMenu, 1u);
            s = GAME_VAR(uint16_t, Duel_TurnStep);
            GAME_VAR(uint16_t, Duel_ListState) &= 0x7fff;
            GAME_VAR(uint16_t, Duel_Phase) &= 0xff;
            GAME_VAR(uint16_t, Duel_TurnStep) = (uint16_t)((s & 0xffu) | 0x1500u);
            return 0;
        }
        if (r == 5) {
            CALL(Sound_PlayMenu, 1u);
            return 1;
        }
        return 0;
    }
    }
}
