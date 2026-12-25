#include "../cards.h"

/* looks up the selection entry whose number matches Event_Arg2 and answers with that card's kind */
GAME_FN(0x40c140, CDECLCALL, uint32_t, Command_AnswerFromSelection, (void)) {
    if (Event_Arg1 == 1) {
        uint32_t wanted = Event_Arg2 & 0xffff;
        for (int index = 0; index < (int)CALL(Selection_GetCount); index++) {
            if (CALL(Selection_GetNumber, index) == wanted) {
                Dialog_Answer = (uint16_t)CALL(Card_Kind, CALL(Selection_GetCardValidated, index));
                break;
            }
        }
    }
    END_COMMAND();
    return STATE;
}
