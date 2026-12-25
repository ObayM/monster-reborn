#include "../cards.h"
#include "../types/cursor.h"

GAME_FN(0x594f00, CDECLCALL, uint32_t, Ask_BanishFromGrave, (Effect *effect))
{
    uint32_t pays = CALL(Player_HasMark, OWNER(effect), KIND_SPIRIT_ELIMINATION);
    uint32_t most = 0;
    switch (KIND(EFFECT_ID(effect))) {
    case KIND_GRAVEDIGGER_GHOUL:
    case KIND_KYCOO_THE_GHOST_DESTROYER:
        most = 2;
        break;
    case KIND_SOUL_RELEASE:
        most = 5;
        break;
    }
    switch (ASKED) {
    case 0:
        effect->target_count = 0;
        if (!CALL(Player_CanBanishGrave, OWNER(effect))) return 1;
        if (pays && !CALL(Field_CountMonsters, OWNER(effect))) return 1;
        if (!pays) {
            uint32_t kind = KIND(EFFECT_ID(effect));
            if (!CALL(Selection_Build, OWNER(effect), kind, 0)) return 1;
        }
        if (KIND(EFFECT_ID(effect)) != KIND_KYCOO_THE_GHOST_DESTROYER) {
            ANSWER = 1;
        } else if (COMPUTER(OWNER(effect))) {
            ANSWER = !pays;
        } else {
            SHOW(0x4f);
            YES_OR_NO(1, 0);
        }
        break;
    case 1:
        if (!ANSWER) return 1;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) &= 0xff;
        if (pays) {
            uint32_t id = CALL(Card_FromKind, KIND_SPIRIT_ELIMINATION);
            CALL(Event_ShowCard, OWNER(effect), id);
            SHOW(0x50);
            ASK_STEP(10);
            return 0;
        }
        if (!COMPUTER(OWNER(effect))) SHOW(0x56);
        break;
    case 2: {
        uint32_t kind = KIND(EFFECT_ID(effect));
        CALL(Selection_Open, OWNER(effect), 0x17 + most, kind, 0);
        break;
    }
    case 3:
        if (!ANSWER) return 1;
        for (int n = 1;; n++) {
            uint32_t *picked = (uint32_t *)CALL(Selection_GetEntryByNumber, n);
            uint32_t serial = SERIAL(*picked);
            uint32_t kind = KIND(ID(picked));
            send_message((*picked >> 12 & 1) << 15 | 0xdf, kind, serial, 0);
            send_message(EFFECT_ID(effect) ? 0x8008 : 8, *picked >> 12 & 1, PLACE_GRAVE, 0);
            CALL(Effect_PushTarget, effect, SERIAL(*picked));
            if (n >= ANSWER) return 1;
        }
    case 10:
        if ((int)CALL(Field_CountMonsters, OWNER(effect)) <= effect->target_count) return 1;
        if (CANCELLED && (GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) & 0xff00 ||
                          KIND(EFFECT_ID(effect)) == KIND_KYCOO_THE_GHOST_DESTROYER)) return 1;
        CALL(Hint_WrongTarget);
        if (!CALL(Pick_ClickedOn, PICK_SET_MONSTER | PICK_MONSTER | PICK_IN_ATTACK | PICK_IN_DEFENSE)) return 0;
        if (!ID(PLACE(Cursor_Player, Cursor_Index))) return 0;
        if (CALL(Effect_HasTarget, effect, Cursor_Player, Cursor_Index)) return 0;
        if (!CALL(Ask_ConfirmTarget, effect, Cursor_Player, Cursor_Index)) return 0;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) += 0x100;
        return GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) >> 8 == most;
    default:
        return 1;
    }
    ASK_STEP(ASKED + 1);
    return 0;
}
