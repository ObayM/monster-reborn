#include "../decomp.h"

/* runs the battle on from the damage step */
GAME_FN(0x5a40f0, CDECLCALL, uint32_t, Battle_FinishFight, (uint32_t param_1, uint32_t param_2)) {
    uint32_t state = (GAME_VAR(uint32_t, ADDR(Question_State)) & 0xffff) >> 9;

    if (state == 0) {
        uint8_t lo = Duel_Phase;
        uint32_t v = GAME_VAR(uint32_t, ADDR(Duel_PhaseStep));

        GAME_VAR(uint16_t, ADDR(Duel_Phase)) = (uint16_t)((uint16_t)lo | 0x0600);
        Duel_PhaseStep = (uint16_t)((v & 0xff01) | 0x1);

        CALL(Duel_ChangeFlag, 0, 1);

        if (param_2 != 0) {
            uint32_t edx = Battle_State;
            uint32_t ecx = Battle_Places & 7;
            edx = (edx << 15) | 0x35;
            CALL(Event_Post, edx, ecx, 1, 0);
        }

        {
            uint32_t g = GAME_VAR(uint32_t, ADDR(Question_State));
            GAME_VAR(uint8_t, ADDR(Battle_State)) |= 0x40;
            Question_State =
                (uint16_t)(((g & 0xfe00) + 0x200) ^ (g & 0x1ff));
        }
        return 0;
    } else if (state == 1) {
        CALL(Battle_Run, param_1);
        return ((GAME_VAR(uint16_t, ADDR(Duel_Phase)) & 0xff00) == 0x900) ? 1 : 0;
    }

    return 0;
}
