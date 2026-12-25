#include "../types/cursor.h"
#include "../types/events.h"

/* the step to stay in when the player must pick again */
static uint32_t DestroyByAttack_WaitStep(void) {
    return (Input_Pressed & INPUT_CANCEL) ? 0x80 : 0x7f;
}

/* Widespread Ruin takes the strongest, Fissure the weakest */
GAME_FN(0x5883c0, CDECLCALL, uint16_t, Run_DestroyByAttack, (Effect *effect)) {
    int32_t best_attack = -1;
    int32_t matches = 0;
    uint32_t best_place = 0xffffffff;

    if (effect->negated) {
        return 0;
    }

    for (int i = 0; i < 5; i++) {
        if (CALL(Effect_IsTarget, effect, 1 - effect->player, i) == 0) {
            continue;
        }

        int32_t attack = (int32_t)CALL(Monster_Attack, 1 - effect->player, i);

        if (attack == best_attack) {
            matches++;
        } else {
            uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;

            if (kind == KIND_WIDESPREAD_RUIN) {
                if (best_attack < 0 || attack > best_attack) {
                    best_attack = attack;
                    best_place = i;
                    matches = 1;
                }
            } else if (kind == KIND_FISSURE) {
                if (best_attack < 0 || attack < best_attack) {
                    best_attack = attack;
                    best_place = i;
                    matches = 1;
                }
            }
        }
    }

    if (matches == 0) {
        return 0;
    }

    if (matches > 1) {
        uint32_t ask_step = Ask_RunStep;

        if (ask_step == 0x7f) {
            CALL(Hint_WrongTarget);

            if (CALL(Pick_ClickedOn, 0xe00000) == 0) {
                return DestroyByAttack_WaitStep();
            }

            uint32_t place = CURSOR.now.place;
            uint32_t index = CURSOR.now.index;
            uint32_t player = CURSOR.now.player;
            uint32_t spot = index + place;

            if (CALL(Effect_IsTarget, effect, player, spot) == 0) {
                return DestroyByAttack_WaitStep();
            }

            if ((int32_t)CALL(Monster_Attack, player, spot) != best_attack) {
                return DestroyByAttack_WaitStep();
            }

            uint32_t confirmed = CALL(Pick_IsConfirmed);
            if (confirmed == 0) {
                return DestroyByAttack_WaitStep();
            }

            uint32_t picked_place = GAME_VAR(uint8_t, ADDR(Cursor_Place));
            uint32_t picked_player = GAME_VAR(uint16_t, ADDR(Cursor_Player));
            uint32_t picked_index = GAME_VAR(uint8_t, ADDR(Cursor_Index));
            uint32_t high = confirmed & 0xffff0000;
            uint32_t event_spot = high | (picked_index << 8) | picked_place;
            uint32_t event_player = picked_player;
            uint32_t event_code = high | (effect->player << 15) | EVENT_LOOK_AT_CARD;

            CALL(Event_Post, event_code, event_player, event_spot, 0);

            best_place = spot;
        } else if (ask_step == 0x80) {
            uint32_t seats = Duel_Seats;

            if (((((seats >> 1) & 3) >> effect->player) & 1) == 0) {
                CALL(Dialog_SetText, 0x62);
                return 0x7f;
            }
        }
    }

    uint32_t target_player = 1 - effect->player;
    CALL(Place_DestroyBy, effect, target_player, best_place);

    return 0;
}
