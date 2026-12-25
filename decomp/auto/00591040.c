#include "../types/cursor.h"
#include "../types/events.h"

GAME_FN(0x591040, CDECLCALL, uint16_t, Run_SkullLair, (Effect *effect)) {
    if (effect->negated) return 0;
    if (PLACE_OF(effect->player, effect->place)->card.id != effect->id) return 0;
    if (effect->targets[0] == 0) return 0;

    uint32_t step = Ask_RunStep;
    if (step == 0x80) {
        if (CALL(Effect_CountTargets, effect) == 0) return 0;
        if (!IS_COMPUTER(effect->player)) {
            CALL(Dialog_SetText, STR(0x6d, "Designate a monster that you wish to destroy."));
            return 0x7f;
        }
        for (uint32_t i = 0; i < 2; i++) {
            uint32_t target_player = effect->player ^ (i == 0 ? 1 : 0);
            for (uint32_t place = 0; place <= 4; place++) {
                if (CALL(Effect_IsTarget, effect, target_player, place) == 0) continue;
                CALL(Event_Post, EVENT_OF(effect->player, EVENT_LOOK_AT_CARD), target_player, place << 8, 0);
                CALL(Place_DestroyBy, effect, target_player, place);
                return 0;
            }
        }
        return 0;
    }
    if (step == 0x7f) {
        if (Input_Pressed & INPUT_CANCEL) return 0x80;
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xe000e0) == 0) return 0x7f;

        uint32_t place = Cursor_Index + Cursor_Place;
        uint32_t player = Cursor_Player;
        if (CALL(Target_SkullLair, effect, ((place & 0xff) << 8) | (player & 0xff)) == 0) return 0x7f;
        if (CALL(Pick_IsConfirmed) == 0) return 0x7f;

        uint32_t arg_player = GAME_VAR(uint16_t, ADDR(Cursor_Player));
        uint32_t arg_index = GAME_VAR(uint8_t, ADDR(Cursor_Index));
        uint32_t arg_place = GAME_VAR(uint8_t, ADDR(Cursor_Place));
        CALL(Event_Post, EVENT_OF(effect->player, EVENT_LOOK_AT_CARD), arg_player, (arg_index << 8) | arg_place, 0);
        CALL(Place_DestroyBy, effect, player, place);
        return 0;
    }
    return 0;
}
