#include "../types/duel.h"

/* Asks which equip card to move and which monster to attach it to, for Tailor of the Fickle. */

GAME_FN(0x595780, CDECLCALL, uint32_t, Ask_TailorOfTheFickle, (Effect *effect, Effect *cause))
{
    uint32_t state = GAME_VAR(uint32_t, ADDR(Ask_TargetStep));
    uint32_t player = 0;
    uint32_t picked_player = 0;
    uint32_t count = 0;
    uint32_t ok = 0;
    uint32_t place = 0;
    uint32_t current_player = 0;
    uint32_t holder_target = 0;
    uint32_t spot = 0;
    uint32_t spot_place = 0;
    uint32_t spot_player = 0;
    uint32_t card_addr = 0;
    uint16_t card_word = 0;
    uint8_t *text = 0;
    uint32_t step = 0;
    uint8_t low = 0;
    uint8_t changed = 0;

    switch (state & 0xff) {
    case 0:
        effect->flags = (uint16_t)(effect->flags & 0x1fff);
        count = CALL(Effect_CountTargets, effect);
        if (count == 0) {
            return 0;
        }
        if ((((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3) >> (effect->player & 1) & 1) == 0) {
            CALL(Dialog_SetText, 0x8b);
        } else {
            count = CALL(Cpu_AskTarget, effect, cause, 0);
            if (count != 0) {
                GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) =
                    (GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) & 0xffffff02u) | 2u;
                return 0;
            }
        }
        goto next_step;

    case 1:
        CALL(Hint_WrongTarget);
        count = CALL(Pick_ClickedOn, 0xff00ff);
        picked_player = Cursor_Player;
        if (count == 0) {
            return 0;
        }
        count = Cursor_Index + Cursor_Place;
        ok = CALL(Target_TailorOfTheFickle, effect, ((uint32_t)(uint8_t)Cursor_Player) | ((count & 0xffu) << 8));
        break;

    case 2:
        count = 0;
        player = 0;
        do {
            current_player = (uint8_t)player;
            place = 0;
            do {
                ok = CALL(Target_NewEquipHolder, effect, cause, ((place & 0xffu) << 8) | current_player);
                if (ok != 0) {
                    count = count + 1;
                }
                place = place + 1;
            } while ((int32_t)place < 5);
            player = player + 1;
        } while ((int32_t)player < 2);

        if (count == 0) {
            return 1;
        }

        if ((((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3) >> (effect->player & 1) & 1) != 0) {
            player = CALL(Effect_GetTarget, effect, 0);
            player = player & 0xffu;
            holder_target = CALL(Effect_GetTarget, effect, 0);
            CALL(Place_AttachedTo, player, (uint8_t)(holder_target >> 8));
            count = 0;
            do {
                player = player ^ 1u;
                place = 0;
                do {
                    ok = CALL(Target_NewEquipHolder, effect, cause, ((place & 0xffu) << 8) | player);
                    if (ok != 0) {
                        CALL(Effect_AddTarget, effect, player, place);
                        return 1;
                    }
                    place = place + 1;
                } while ((int32_t)place < 5);
                count = count + 1;
            } while (count < 2);
            return 1;
        }

        spot = CALL(Effect_GetTarget, effect, 0);
        spot_place = (spot >> 8) & 0xffu;
        spot_player = spot & 1u;
        card_addr = ADDR(Place_Card) + spot_place * 0x90u + spot_player * 0xd44u;
        card_word = *(uint16_t *)card_addr;
        picked_player = CALL(Card_Name, (uint32_t)(card_word & 0xfffu));
        text = (uint8_t *)guest_frame() + 0x14;
        CALL(Format_ExpandString, text, 0x8c, picked_player);
        CALL(Dialog_SetText, text);
        goto next_step;

    case 3:
        CALL(Hint_WrongTarget);
        count = CALL(Pick_ClickedOn, 0xe000e0);
        picked_player = Cursor_Player;
        if (count == 0) {
            return 0;
        }
        count = Cursor_Index + Cursor_Place;
        ok = CALL(Target_NewEquipHolder, effect, cause, ((uint32_t)(uint8_t)Cursor_Player) | ((count & 0xffu) << 8));
        break;

    default:
        return 1;
    }

    if (ok == 0) {
        return 0;
    }
    count = CALL(Ask_ConfirmTarget, effect, picked_player, count);
    if (count == 0) {
        return 0;
    }

next_step:
    step = GAME_VAR(uint32_t, ADDR(Ask_TargetStep));
    low = (uint8_t)step;
    changed = (uint8_t)((uint8_t)(low + 1) ^ low);
    GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = step ^ (uint32_t)changed;
    return 0;
}
