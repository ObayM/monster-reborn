#include "../decomp.h"

/* clears flag bit 14 of Command_State; if selector at Event_Arg1 == 1, looks up entry matching low16(Event_Arg2) and stores its card id */
GAME_FN(0x40c140, CDECLCALL, uint32_t, Command_AnswerFromSelection, (void)) {
    uint32_t edi = Event_Arg2 & 0xffff;
    uint32_t sel = (uint32_t)Event_Arg1;

    if (sel - 1 == 0) {
        int esi = 0;
        int count = (int)CALL(Selection_GetCount);
        if (count > 0) {
            do {
                uint32_t v = CALL(Selection_GetNumber, (uint32_t)esi);
                if (v == edi) {
                    uint32_t x = CALL(Selection_GetCardValidated, (uint32_t)esi);
                    uint32_t id = CALL(Card_Kind, x);
                    Dialog_Answer = (uint16_t)id;
                    break;
                }
                esi = esi + 1;
                count = (int)CALL(Selection_GetCount);
            } while (esi < count);
        }
    }

    {
        uint32_t e = Command_State;
        e = e & 0xffffbfffu;
        Command_State = e;
        return e;
    }
}
