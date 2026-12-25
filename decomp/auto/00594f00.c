#include "../cards.h"

GAME_FN(0x594f00, CDECLCALL, uint32_t, Ask_BanishFromGrave, (uint8_t *card))
{
    uint32_t pays = CALL(Player_HasMark, OWNER(card), 0x60f), most = 0;
    switch (KIND(EFFECT_ID(card))) {
    case 0x3f3: case 0x5e7: most = 2; break;
    case 0x400: most = 5;
    }
    switch (ASKED) {
    case 0:
        FIELD(uint16_t, card, 4) &= 0x1fff;
        if (!CALL(Player_CanBanishGrave, OWNER(card))) return 1;
        if (pays) { if (!CALL(Field_CountMonsters, OWNER(card))) return 1; }
        else {
            uint32_t kind = KIND(EFFECT_ID(card));
            if (!CALL(Selection_Build, OWNER(card), kind, 0)) return 1;
        }
        if (KIND(EFFECT_ID(card)) != 0x5e7) ANSWER = 1;
        else if (COMPUTER(OWNER(card))) ANSWER = !pays;
        else { SHOW(0x4f); YES_OR_NO(1, 0); }
        break;
    case 1:
        if (!ANSWER) return 1;
        GAME_VAR(uint16_t, Ask_TargetStep) &= 0xff;
        if (pays) {
            uint32_t id = CALL(Card_FromKind, 0x60f);
            CALL(Event_ShowCard, OWNER(card), id);
            SHOW(0x50);
            ASK_STEP(10);
            return 0;
        }
        if (!COMPUTER(OWNER(card))) SHOW(0x56);
        break;
    case 2: {
        uint32_t kind = KIND(EFFECT_ID(card));
        CALL(Selection_Open, OWNER(card), 0x17 + most, kind, 0);
        break;
    }
    case 3:
        if (!ANSWER) return 1;
        for (int n = 1;; n++) {
            uint32_t *picked = (uint32_t *)CALL(sub_40cd00, n), serial = SERIAL(*picked), kind = KIND(ID(picked));
            send_message((*picked >> 12 & 1) << 15 | 0xdf, kind, serial, 0);
            send_message(EFFECT_ID(card) ? 0x8008 : 8, *picked >> 12 & 1, 0xe, 0);
            CALL(Effect_PushTarget, card, SERIAL(*picked));
            if (n >= ANSWER) return 1;
        }
    case 10:
        if ((int)CALL(Field_CountMonsters, OWNER(card)) <= FIELD(uint16_t, card, 4) >> 13) return 1;
        if (CANCELLED && (GAME_VAR(uint16_t, Ask_TargetStep) & 0xff00 || KIND(EFFECT_ID(card)) == 0x5e7)) return 1;
        CALL(Hint_WrongTarget);
        if (!CALL(Pick_ClickedOn, 0xf0)) return 0;
        if (!ID(PLACE(GAME_VAR(uint32_t, Cursor_Player), GAME_VAR(uint32_t, Cursor_Index)))) return 0;
        if (CALL(Effect_HasTarget, card, GAME_VAR(uint32_t, Cursor_Player), GAME_VAR(uint32_t, Cursor_Index))) return 0;
        if (!CALL(Ask_ConfirmTarget, card, GAME_VAR(uint32_t, Cursor_Player), GAME_VAR(uint32_t, Cursor_Index))) return 0;
        GAME_VAR(uint16_t, Ask_TargetStep) += 0x100;
        return GAME_VAR(uint16_t, Ask_TargetStep) >> 8 == most;
    default: return 1;
    }
    ASK_STEP(ASKED + 1);
    return 0;
}
