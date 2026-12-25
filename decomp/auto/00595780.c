#include "../types/duel.h"

/* IS_COMPUTER with all four bytes read */
static inline int Tailor_IsComputer(uint32_t player) {
    return (((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3) >> player & 1) != 0;
}

/* the low byte of the word is the step, the bytes above it stay */
static inline void TailorAsk_NextStep(void) {
    uint32_t word = GAME_VAR(uint32_t, ADDR(Ask_TargetStep));
    GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = word ^ (uint8_t)((word + 1) ^ word);
}

/* Asks which equip card to move and which monster to attach it to, for Tailor of the Fickle. */
GAME_FN(0x595780, CDECLCALL, uint32_t, Ask_TailorOfTheFickle, (Effect *effect, Effect *cause))
{
    switch (GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) & 0xff) {
    case 0:
        effect->flags &= 0x1fff;    /* target_count = 0 */
        if (CALL(Effect_CountTargets, effect) == 0)
            return 0;
        if (!Tailor_IsComputer(effect->player)) {
            /* "Designate the Equip Card that you wish to switch over." */
            CALL(Dialog_SetText, 0x8b);
        } else {
            if (CALL(Cpu_AskTarget, effect, cause, 0) != 0) {
                GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) =
                    (GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) & 0xffffff00) | 2;
                return 0;
            }
        }
        break;

    case 1: {   /* the player picks the equip card */
        CALL(Hint_WrongTarget);
        uint32_t clicked = CALL(Pick_ClickedOn, 0xff00ff);
        uint32_t player = Cursor_Player;
        if (clicked == 0)
            return 0;
        uint32_t place = Cursor_Index + Cursor_Place;
        if (CALL(Target_TailorOfTheFickle, effect, (uint8_t)Cursor_Player | (place & 0xff) << 8) == 0)
            return 0;
        if (CALL(Ask_ConfirmTarget, effect, player, place) == 0)
            return 0;
        break;
    }

    case 2:
        uint32_t holders = 0;
        for (uint32_t side = 0; (int32_t)side < 2; side++) {
            uint32_t who = (uint8_t)side;
            for (uint32_t at = 0; (int32_t)at < 5; at++) {
                if (CALL(Target_NewEquipHolder, effect, cause, (at & 0xff) << 8 | who) != 0)
                    holders++;
            }
        }
        if (holders == 0)
            return 1;

        if (Tailor_IsComputer(effect->player)) {
            /* the other side of the equip card first, then its own */
            uint32_t side = CALL(Effect_GetTarget, effect, 0) & 0xff;
            uint32_t equipped = CALL(Effect_GetTarget, effect, 0);
            CALL(Place_AttachedTo, side, (uint8_t)(equipped >> 8));
            for (int32_t i = 0; i < 2; i++) {
                side ^= 1;
                for (int32_t at = 0; at < 5; at++) {
                    if (CALL(Target_NewEquipHolder, effect, cause, (at & 0xff) << 8 | side) != 0) {
                        CALL(Effect_AddTarget, effect, side, at);
                        return 1;
                    }
                }
            }
            return 1;
        }

        uint32_t equip = CALL(Effect_GetTarget, effect, 0);
        Place *moved = PLACE_OF(equip, (equip >> 8) & 0xff);
        uint32_t name = CALL(Card_Name, moved->card.id);
        char *shown = (char *)(guest_frame() + 0x14);
        /* "Designate the monster that you wish to switch over %s." */
        CALL(Format_ExpandString, shown, 0x8c, name);
        CALL(Dialog_SetText, shown);
        break;

    case 3: {   /* the player picks the new monster */
        CALL(Hint_WrongTarget);
        uint32_t clicked = CALL(Pick_ClickedOn, 0xe000e0);
        uint32_t player = Cursor_Player;
        if (clicked == 0)
            return 0;
        uint32_t place = Cursor_Index + Cursor_Place;
        if (CALL(Target_NewEquipHolder, effect, cause, (uint8_t)Cursor_Player | (place & 0xff) << 8) == 0)
            return 0;
        if (CALL(Ask_ConfirmTarget, effect, player, place) == 0)
            return 0;
        break;
    }

    default:
        return 1;
    }

    TailorAsk_NextStep();
    return 0;
}
