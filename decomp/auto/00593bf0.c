#include "../decomp.h"

GAME_FN(0x593bf0, CDECLCALL, uint32_t, Ask_MooyanCurry, (uint8_t *param)) {
    uint8_t sel = Duel_Seats;
    uint32_t table = ((uint32_t)sel >> 1) & 3u;
    uint32_t bit_index = (uint32_t)(FIELD(uint16_t, param, 2) & 1);
    uint32_t selected = (table >> (bit_index & 31u)) & 1u;

    if (selected != 0) {
        CALL(Effect_PushTarget, param, 0u);
        return 1;
    }

    uint8_t state = (uint8_t)GAME_VAR(uint16_t, ADDR(Ask_TargetStep));

    if (state != 0) {
        if (state != 1) {
            return 1;
        }

        uint16_t value = (uint16_t)((FIELD(uint16_t, param, 2) & 1u) ^
                                    Dialog_Answer);
        CALL(Effect_PushTarget, param, (uint32_t)value);

        uint8_t al = (uint8_t)GAME_VAR(uint16_t, ADDR(Ask_TargetStep));
        uint8_t toggle = (uint8_t)((uint8_t)(al + 1u) ^ al);
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) =
            (uint16_t)(GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^ (uint16_t)toggle);
        return 0;
    }

    FIELD(uint16_t, param, 4) &= 0x1fffu;
    CALL(Dialog_SetText, 0x67u);
    CALL(Dialog_SetKind, 2u, 0u);

    uint8_t al = (uint8_t)GAME_VAR(uint16_t, ADDR(Ask_TargetStep));
    uint8_t toggle = (uint8_t)((uint8_t)(al + 1u) ^ al);
    GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) =
        (uint16_t)(GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^ (uint16_t)toggle);
    return 0;
}
