#include "../decomp.h"

/* polls and advances a status state machine stored in globals Cpu_MainStep/Cpu_SubStep */
static void sub_5b76c0_toggleState(uint32_t state_cl) {
    uint32_t dx = ((state_cl + 1u) ^ state_cl) & 0xffu;
    uint16_t old = GAME_VAR(uint16_t, Cpu_SubStep);
    GAME_VAR(uint16_t, Cpu_SubStep) = (uint16_t)(old ^ (uint16_t)dx);
}

GAME_FN(0x5b76c0, CDECLCALL, uint32_t, Cpu_StepPrepareBattle, (void)) {
    uint8_t state = GAME_VAR(uint8_t, Cpu_SubStep);

    if (state == 0) {
        uint32_t arg = GAME_VAR(uint8_t, Duel_Phase) & 1u;
        if (CALL(Cpu_UseMonsters, arg) == 0) {
            uint32_t cur_state = GAME_VAR(uint8_t, Cpu_SubStep);
            GAME_VAR(uint16_t, Cpu_MainStep) =
                (uint16_t)(GAME_VAR(uint16_t, Cpu_MainStep) & 0x00ffu);
            sub_5b76c0_toggleState(cur_state);
        }
        return 0;
    }

    if (state == 1) {
        if ((GAME_VAR(uint16_t, Cpu_MainStep) & 0xff00u) <= 0x400u) {
            for (;;) {
                uint32_t cur_x = GAME_VAR(uint16_t, Cpu_MainStep);
                uint32_t high = (cur_x >> 8) & 0xffu;
                uint32_t arg = GAME_VAR(uint8_t, Duel_Phase) & 1u;

                if (CALL(Cpu_SetPosition, arg, high, 0) != 0)
                    return 0;

                cur_x = GAME_VAR(uint16_t, Cpu_MainStep);
                uint32_t new_high = (cur_x & 0xff00u) + 0x100u;
                uint32_t low = cur_x & 0xffu;
                uint16_t new_x = (uint16_t)((new_high ^ low) & 0xffffu);
                GAME_VAR(uint16_t, Cpu_MainStep) = new_x;

                if ((GAME_VAR(uint16_t, Cpu_MainStep) & 0xff00u) > 0x400u)
                    break;
            }
            sub_5b76c0_toggleState((uint32_t)GAME_VAR(uint8_t, Cpu_SubStep));
        } else {
            sub_5b76c0_toggleState((uint32_t)state);
        }
        return 0;
    }

    if (state == 2) {
        uint32_t arg = GAME_VAR(uint8_t, Duel_Phase) & 1u;
        if (CALL(Cpu_UseMonsters, arg) == 0) {
            uint32_t cur_state = GAME_VAR(uint8_t, Cpu_SubStep);
            sub_5b76c0_toggleState(cur_state);
        }
        return 0;
    }

    return 1;
}
