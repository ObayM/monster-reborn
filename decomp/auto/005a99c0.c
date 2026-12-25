#include "../types/cursor.h"

/* Asks a player for attributes: a human gets a dialog, the computer picks them from its best monsters */
GAME_FN(0x5a99c0, CDECLCALL, uint32_t, Ask_Attribute, (uint32_t player, uint32_t request)) {
    if (!IS_COMPUTER(player)) {
        uint16_t state = Question_State;
        if ((state & 0xfe00) != 0) {
            Question_Result = Dialog_Answer;
            return 1;
        }
        CALL(Dialog_SetText, STR(0xf2, "Select @3Attribute@0."));
        CALL(Dialog_SetKind, DIALOG_ATTRIBUTES, request);
        state = Question_State;
        Question_State = (uint16_t)(((state & 0xfe00) + 0x200) ^ (state & 0x1ff));
        return 0;
    }

    uint32_t wanted = (request >> 8) & 0xff;
    uint32_t needed = request & 0xff;
    int32_t slot = -1;
    Dialog_Answer = 0;
    uint32_t opponent = 1 - player;
    int32_t tries = 2;
    do {
        slot = (int32_t)CALL(Cpu_PickBestMonster, player, opponent, slot, 1, 0);
        if (slot >= 0) {
            uint32_t owner = (uint32_t)((-1 - player) & 1);
            uint16_t card_word = FIELD(uint16_t, (void *)ADDR(Place_Card), (uint32_t)slot * 0x90 + owner * 0xd44);
            uint32_t attribute = CALL(Card_Attribute, (uint32_t)(card_word & 0xfff)) & 0xffff;
            if (attribute > 0 && attribute < 7) {
                uint32_t bit = 1u << ((attribute - 1) & 31);
                if ((wanted & bit) != 0 && needed != 0) {
                    Dialog_Answer |= (uint16_t)bit;
                    wanted ^= bit;
                    needed--;
                }
            }
        }
    } while (--tries != 0);

    if ((int32_t)needed > 0) {
        int32_t count = (int32_t)needed;
        do {
            int32_t start = (int32_t)CALL(Rand_Range, 6);
            int32_t offset = 0;
            for (;;) {
                uint32_t bit = 1u << (((offset + start) % 6) & 31);
                if ((wanted & bit) != 0) {
                    Dialog_Answer |= (uint16_t)bit;
                    wanted ^= bit;
                    break;
                }
                offset++;
                if (offset >= 6) break;
            }
            count--;
        } while (count != 0);
    }

    Question_Result = Dialog_Answer;
    return 1;
}
