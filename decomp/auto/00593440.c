#include "../types/cursor.h"

/* the usual question for one target */
GAME_FN(0x593440, CDECLCALL, uint32_t, Ask_PickTarget, (Effect *effect, Effect *cause)) {
    uint8_t state = Ask_TargetStep;

    if (state == 0) {
        effect->target_count = 0;
        if (CALL(Effect_CountTargets, effect) == 0)
            return 1;
        CALL(Dialog_AskTarget, effect, cause);
        uint8_t cur = Ask_TargetStep;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)(uint8_t)((cur + 1) ^ cur);
        return 0;
    }

    if (state != 1)
        return 1;

    CALL(Hint_WrongTarget);
    if (CALL(Cursor_IsOnCard) != 0) {
        uint32_t place = Cursor_Place;
        if ((int32_t)place <= PLACE_FIELD) {
            uint32_t index = Cursor_Index;
            uint32_t player = Cursor_Player;
            uint32_t spot = index + place;
            if (CALL(Effect_IsTarget, effect, player, spot) != 0 &&
                CALL(Ask_ConfirmTarget, effect, player, spot) != 0)
                return 1;
        }
    }

    if (Input_Pressed & INPUT_CANCEL) {
        uint8_t cur = Ask_TargetStep;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)(uint8_t)((cur - 1) ^ cur);
    }
    return 0;
}
