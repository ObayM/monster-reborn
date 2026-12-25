#include "../types/cursor.h"

/* asks the player yes or no about a card; the computer answers some cards by itself */
GAME_FN(0x5bc7d0, CDECLCALL, uint32_t, Ask_YesNo, (uint32_t player, uint32_t kind, uint32_t card)) {
    uint32_t buf[64];
    uint32_t old_state = GAME_VAR(uint32_t, ADDR(Question_State));
    uint32_t step = (old_state & 0xffff) >> 9;

    if (step == 0) {
        uint8_t seats = Duel_Seats;
        uint32_t is_computer = ((((uint32_t)seats >> 1) & 3) >> (player & 0x1f)) & 1;
        if (is_computer) {
            uint32_t id = kind & 0xffff;
            if (id == KIND_KURIBOH || id == KIND_MAGIC_DRAIN || id == KIND_GILASAURUS)
                Question_Result = 1;
            else
                Question_Result = 0;
            return 1;
        }
        uint32_t new_state = ((old_state & 0xfe00) + 0x200) ^ (old_state & 0x1ff);
        Question_State = (uint16_t)new_state;
        return 0;
    }

    if (step != 1) {
        Question_Result = Dialog_Answer;
        return 1;
    }

    uint32_t id = kind & 0xffff;
    int ask = 1;

    if (id > KIND_PROHIBITION) {
        if (id == KIND_MAGIC_DRAIN) {
            CALL(Text_Copy, buf, 0xb);
        } else if (id == KIND_GILASAURUS) {
            uint32_t name = CALL(Card_FromKind, kind);
            name = CALL(Card_Name, name);
            CALL(Format_ExpandString, buf, 0xe, name);
        } else {
            uint32_t name = CALL(Card_FromKind, kind);
            name = CALL(Card_Name, name);
            CALL(Format_ExpandString, buf, 0xfa, name);
        }
    } else if (id == KIND_PROHIBITION) {
        uint32_t name = CALL(Card_Name, card);
        CALL(Format_ExpandString, buf, 0x106, name);
        ask = 0;
    } else if (id == KIND_KURIBOH) {
        uint32_t name = CALL(Card_FromKind, kind);
        name = CALL(Card_Name, name);
        CALL(Format_ExpandString, buf, 0xe3, name);
    } else if (id == KIND_MAJOR_RIOT) {
        CALL(Text_Copy, buf, 0xed);
        ask = 0;
    } else {
        uint32_t name = CALL(Card_FromKind, kind);
        name = CALL(Card_Name, name);
        CALL(Format_ExpandString, buf, 0xfa, name);
    }

    CALL(Dialog_SetText, buf);
    if (ask)
        CALL(Dialog_SetKind, DIALOG_YES_NO, 0);

    uint32_t state = GAME_VAR(uint32_t, ADDR(Question_State));
    uint32_t new_state = ((state & 0xfe00) + 0x200) ^ (state & 0x1ff);
    Question_State = (uint16_t)new_state;
    return 0;
}
