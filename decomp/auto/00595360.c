#include "../types/cursor.h"

/* target picking for Fairy's Hand Mirror and Shift: choose a monster on either side of the table */
GAME_FN(0x595360, CDECLCALL, uint32_t, Ask_FairysHandMirror, (Effect *effect, Effect *cause)) {
    if (Ask_TargetStep == 0) {
        effect->target_count = 0;
        uint32_t computer = ((((uint32_t)Duel_Seats >> 1) & 3) >> (effect->player & 1)) & 1;
        if (!computer) {
            uint32_t buf = (uint32_t)((uint8_t *)guest_frame() + 0x14);
            uint32_t name = CALL(Card_Name, (uint32_t)cause->id);
            CALL(Format_ExpandString, buf, 0x8a, name);
            CALL(Dialog_SetText, buf);
        }
        uint32_t step = Ask_TargetStep;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)(((step + 1) & 0xff) ^ step);
        return 0;
    }

    uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;
    uint32_t pick;
    if (kind == KIND_FAIRYS_HAND_MIRROR) {
        pick = 0xf000f0;
    } else if (kind == KIND_SHIFT) {
        pick = 0xf0;
    } else {
        pick = ORIG_STACK(uint32_t, 0x10);
    }

    uint32_t computer = ((((uint32_t)Duel_Seats >> 1) & 3) >> (effect->player & 1)) & 1;
    if (computer != 0) {
        for (uint32_t side = 0; side < 2; side++) {
            uint32_t player = effect->player ^ side;
            for (uint32_t place = 0; place < 5; place++) {
                if (CALL(Effect_CanRetarget, cause, player, place) != 0) {
                    CALL(Effect_AddTarget, effect, player, place);
                    return 1;
                }
            }
            if ((CALL(Card_Kind, effect->id) & 0xffff) == KIND_SHIFT) {
                return 1;
            }
        }
        return 1;
    }

    CALL(Hint_WrongTarget);
    if (CALL(Pick_ClickedOn, pick) != 0) {
        uint32_t place = Cursor_Place;
        uint32_t index = Cursor_Index;
        uint32_t player = Cursor_Player;
        uint32_t spot = index + place;
        if (CALL(Effect_CanRetarget, cause, player, spot) != 0) {
            if (CALL(Ask_ConfirmTarget, effect, player, spot) != 0) {
                return 1;
            }
        }
    }
    if (Input_Pressed & INPUT_CANCEL) {
        uint32_t step = Ask_TargetStep;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)(((step - 1) & 0xff) ^ step);
    }
    return 0;
}
