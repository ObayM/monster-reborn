#include "../types/cursor.h"

/* Lets the player pick two of their monsters and one of the opponent's, or the computer picks them. */
static void IncrementTargetStep(void) {
    uint32_t value = GAME_VAR(uint32_t, ADDR(Ask_TargetStep));
    GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = (value & 0xffffff00) | ((value + 1) & 0xff);
}

static void DecrementTargetStep(void) {
    uint32_t value = GAME_VAR(uint32_t, ADDR(Ask_TargetStep));
    GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = (value & 0xffffff00) | ((value - 1) & 0xff);
}

GAME_FN(0x594c00, CDECLCALL, uint32_t, Ask_TwoProngedAttack, (Effect *effect)) {
    uint32_t seats = Duel_Seats;
    uint32_t computer = ((seats >> 1) & 3) >> effect->player;

    if ((computer & 1) == 0) {
        switch (GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) & 0xff) {
        case 0:
            CALL(Dialog_SetText, 0x82);
            effect->target_count = 0;
            IncrementTargetStep();
            return 0;
        case 1:
            if ((Input_Pressed & 0x102) != 0) {
                DecrementTargetStep();
                return 0;
            }
            CALL(Hint_WrongTarget);
            if (CALL(Pick_ClickedOn,
                     PICK_SET_MONSTER | PICK_MONSTER | PICK_IN_ATTACK | PICK_IN_DEFENSE) == 0) return 0;
            {
                uint32_t cursor_player = Cursor_Player;
                uint32_t cursor_place = Cursor_Index + Cursor_Place;
                if (CALL(Effect_IsTarget, effect, cursor_player, cursor_place) == 0) return 0;
                if (CALL(Ask_ConfirmTarget, effect, cursor_player, cursor_place) == 0) return 0;
            }
            IncrementTargetStep();
            return 0;
        case 2:
            CALL(Dialog_SetText, 0x83);
            IncrementTargetStep();
            return 0;
        case 3:
            if ((Input_Pressed & 0x102) != 0) {
                DecrementTargetStep();
                return 0;
            }
            CALL(Hint_WrongTarget);
            if (CALL(Pick_ClickedOn,
                     PICK_SET_MONSTER | PICK_MONSTER | PICK_IN_ATTACK | PICK_IN_DEFENSE) == 0) return 0;
            {
                uint32_t cursor_player = Cursor_Player;
                uint32_t cursor_place = Cursor_Index + Cursor_Place;
                uint32_t target = CALL(Effect_GetTarget, effect, 0);
                if (target == TABLE_SPOT(cursor_player & 0xff, cursor_place & 0xff)) return 0;
                if (CALL(Effect_IsTarget, effect, cursor_player, cursor_place) == 0) return 0;
                if (CALL(Ask_ConfirmTarget, effect, cursor_player, cursor_place) == 0) return 0;
            }
            IncrementTargetStep();
            return 0;
        case 4:
            CALL(Dialog_SetText, 0x84);
            IncrementTargetStep();
            return 0;
        case 5:
            if ((Input_Pressed & 0x102) == 0) {
                CALL(Hint_WrongTarget);
                if (CALL(Pick_ClickedOn,
                         (PICK_SET_MONSTER | PICK_MONSTER | PICK_IN_ATTACK | PICK_IN_DEFENSE) << 16) != 0) {
                    uint32_t cursor_player = Cursor_Player;
                    uint32_t cursor_place = Cursor_Index + Cursor_Place;
                    if (CALL(Effect_IsTarget, effect, cursor_player, cursor_place) != 0) {
                        if (CALL(Ask_ConfirmTarget, effect, cursor_player, cursor_place) != 0) return 1;
                    }
                }
                return 0;
            }
            DecrementTargetStep();
            return 0;
        default:
            return 1;
        }
    }

    effect->target_count = 0;

    int32_t target = (int32_t)CALL(Cpu_PickTarget, effect, effect->player, -1, -1, -1);
    if (target < 0) return 1;
    if (CALL(Ask_ConfirmTarget, effect, effect->player, target) == 0) return 1;

    target = (int32_t)CALL(Cpu_PickTarget, effect, effect->player, -1, -1, target);
    if (target < 0) return 1;
    if (CALL(Ask_ConfirmTarget, effect, effect->player, target) == 0) return 1;

    target = (int32_t)CALL(Cpu_PickTarget, effect, 1 - effect->player, 1, 0, -1);
    if (target < 0) return 1;
    CALL(Ask_ConfirmTarget, effect, 1 - effect->player, target);
    return 1;
}
