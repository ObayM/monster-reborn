#include "../types/cursor.h"

/* step handler for Blast Juggler's target selection */
GAME_FN(0x593cf0, CDECLCALL, uint32_t, Ask_BlastJuggler, (Effect *effect)) {
    if (IS_COMPUTER(effect->from & 1)) {
        effect->target_count = 0;
        if ((int32_t)CALL(Effect_CountTargets, effect) < 2)
            return 1;

        uint32_t count = 0;
        for (int32_t outer = 0; outer < 2; outer++) {
            uint32_t target_player = (effect->from & 1) ^ (outer == 0);
            for (int32_t place = 0; place < 5; place++) {
                uint32_t target = (place << 8) | target_player;
                if (CALL(Target_BlastJuggler, effect, target) != 0) {
                    CALL(Effect_AddTarget, effect, target_player, place);
                    count++;
                    if (count == 2)
                        return 1;
                }
            }
        }
        return 1;
    }

    switch (Ask_TargetStep) {
    case 0:
        effect->target_count = 0;
        if ((int32_t)CALL(Effect_CountTargets, effect) < 2)
            return 1;
        Ask_TargetStep = Ask_TargetStep + 1;
        return 0;
    case 1:
        CALL(Dialog_SetText, 0x69);
        Ask_TargetStep = Ask_TargetStep + 1;
        return 0;
    case 2: {
        if (Input_Pressed & INPUT_CANCEL) {
            Ask_TargetStep = Ask_TargetStep - 1;
            return 0;
        }
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xe000e0) == 0)
            return 0;
        uint32_t player = CURSOR.now.player;
        uint32_t place = CURSOR.now.index + CURSOR.now.place;
        uint32_t target = ((place & 0xff) << 8) | (player & 0xff);
        if (CALL(Target_BlastJuggler, effect, target) == 0)
            return 0;
        if (CALL(Ask_ConfirmTarget, effect, player, place) == 0)
            return 0;
        uint32_t monsters = CALL(Field_CountMonsters, 1);
        monsters += CALL(Field_CountMonsters, 0);
        if (monsters != 1) {
            Ask_TargetStep = Ask_TargetStep + 1;
            return 0;
        }
        return 1;
    }
    case 3:
        CALL(Dialog_SetText, 0x6a);
        Ask_TargetStep = Ask_TargetStep + 1;
        return 0;
    case 4: {
        if (Input_Pressed & INPUT_CANCEL) {
            Ask_TargetStep = Ask_TargetStep - 1;
            return 0;
        }
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xe000e0) == 0)
            return 0;
        uint32_t player = CURSOR.now.player;
        uint32_t place = CURSOR.now.index + CURSOR.now.place;
        uint32_t target = ((place & 0xff) << 8) | (player & 0xff);
        if (CALL(Effect_GetTarget, effect, 0) == target)
            return 0;
        if (CALL(Target_BlastJuggler, effect, target) == 0)
            return 0;
        if (CALL(Ask_ConfirmTarget, effect, player, place) == 0)
            return 0;
        return 1;
    }
    default:
        return 0;
    }
}
