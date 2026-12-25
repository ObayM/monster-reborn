#include "../types/cursor.h"

GAME_FN(0x593bf0, CDECLCALL, uint32_t, Ask_MooyanCurry, (Effect *effect)) {
    uint8_t seats = Duel_Seats;
    uint32_t computer_players = ((uint32_t)seats >> 1) & 3;
    uint32_t bit_index = (uint32_t)(effect->player & 1);
    uint32_t selected = (computer_players >> bit_index) & 1;

    if (selected != 0) {
        CALL(Effect_PushTarget, effect, 0);
        return 1;
    }

    uint8_t state = (uint8_t)GAME_VAR(uint16_t, ADDR(Ask_TargetStep));
    if (state != 0) {
        if (state != 1) return 1;

        uint16_t target = (uint16_t)((effect->player & 1) ^ Dialog_Answer);
        CALL(Effect_PushTarget, effect, target);

        uint8_t step = (uint8_t)GAME_VAR(uint16_t, ADDR(Ask_TargetStep));
        uint8_t toggle = (uint8_t)((uint8_t)(step + 1u) ^ step);
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) =
            (uint16_t)(GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^ (uint16_t)toggle);
        return 0;
    }

    effect->target_count = 0;
    CALL(Dialog_SetText, 0x67);
    CALL(Dialog_SetKind, DIALOG_TWO_CHOICES, 0);

    uint8_t step = (uint8_t)GAME_VAR(uint16_t, ADDR(Ask_TargetStep));
    uint8_t toggle = (uint8_t)((uint8_t)(step + 1u) ^ step);
    GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) =
        (uint16_t)(GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^ (uint16_t)toggle);
    return 0;
}
