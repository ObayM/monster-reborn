#include "../types/chain.h"

/* IS_COMPUTER with all four bytes read */
static inline int Kunai_IsComputer(uint32_t player) {
    return (((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3) >> player & 1) != 0;
}

/* Asking which monster Kunai With Chain is attached to. */
GAME_FN(0x594520, CDECLCALL, uint32_t, Ask_KunaiWithChain, (Effect *effect))
{
    switch (Ask_TargetStep) {
    case 0: {
        /* set when it answers an attack by the other player's monster, which can be targeted */
        int foreign_attacker = 0;

        effect->flags &= 0x1fff;    /* target_count = 0 */
        int32_t targets = CALL(Effect_CountTargets, effect);

        if (effect->index == TRIGGER_ATTACK) {
            uint8_t player = FIELD(uint8_t, effect, 0x10);
            uint32_t place = FIELD(uint8_t, effect, 0x11);
            Place *attacker = PLACE_OF(player, place);
            if (attacker->card.id != 0 && !attacker->defense && CALL(Place_CanBeTargeted, player, place) != 0
                && (effect->from & 1) != player)
                foreign_attacker = 1;
        }

        if (targets < 1) {
            if (foreign_attacker)
                Dialog_Answer = 0;
        } else if (!foreign_attacker) {
            Dialog_Answer = 1;
        } else if (Kunai_IsComputer(effect->from & 1)) {
            Dialog_Answer = 2;
        } else {
            CALL(Dialog_SetText, 0x103);
            CALL(Dialog_SetKind, 3, 0xffffffff);
        }
        break;
    }

    case 1:
        effect->targets[2] = (uint16_t)(Dialog_Answer + 1);
        if (Dialog_Answer == 0)
            return 1;
        break;

    case 2: {
        uint32_t player = effect->from & 1;
        if (Kunai_IsComputer(player)) {
            uint32_t target = CALL(Cpu_PickEquipTarget, effect, player, 0xffffffff, 1);
            CALL(Effect_AddTarget, effect, effect->from & 1, target);
            return 1;
        }
        CALL(Dialog_SetText, 0x79);
        break;
    }

    case 3: {
        if ((Input_Pressed & 0x102) != 0) {
            Ask_TargetStep--;
            return 0;
        }
        CALL(Hint_WrongTarget);
        uint32_t clicked = CALL(Pick_ClickedOn, 0xe0);
        uint32_t player = Cursor_Player;
        if (clicked == 0)
            return 0;
        uint32_t place = Cursor_Index + Cursor_Place;
        if (CALL(Effect_IsTarget, effect, Cursor_Player, place) == 0)
            return 0;
        if (CALL(Ask_ConfirmTarget, effect, player, place) == 0)
            return 0;
        Ask_TargetStep++;
        return 1;
    }

    default:
        return 0;
    }

    Ask_TargetStep++;
    return 0;
}
