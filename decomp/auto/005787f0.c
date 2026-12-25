#include "../decomp.h"

GAME_FN(0x5787f0, CDECLCALL, void, Player_GainLife, (uint32_t param_1, uint32_t param_2)) {
    if (param_2 == 0) {
        return;
    }

    if ((int32_t)param_2 > 0xffff) {
        param_2 = 0xffff;
    }

    CALL(Event_Post,
               (param_1 != 0 ? 0x8000u : 0u) | 0x42u,
               param_2,
               0u,
               1u);

    CALL(Trigger_Post,
               (uint32_t)(GAME_VAR(uint8_t, Duel_Phase) & 1u),
               0x11u,
               ((param_1 & 0xffffu) << 16) | (param_2 & 0xffffu));

    CALL(Field_CountRapidFireMagician, param_1);
}
