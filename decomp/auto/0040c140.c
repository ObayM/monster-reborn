#include "../decomp.h"

/* clears flag bit 14 of Command_State; if selector at Event_Arg1 == 1, looks up entry matching low16(Event_Arg2) and stores its card id */
GAME_FN(0x40c140, CDECLCALL, uint32_t, sub_40c140, (void)) {
    uint32_t edi = GAME_VAR(uint32_t, Event_Arg2) & 0xffff;
    uint32_t sel = (uint32_t)GAME_VAR(uint16_t, Event_Arg1);

    if (sel - 1 == 0) {
        int esi = 0;
        int count = (int)CALL(sub_40cae0);
        if (count > 0) {
            do {
                uint32_t v = CALL(Selection_GetNumber, (uint32_t)esi);
                if (v == edi) {
                    uint32_t x = CALL(sub_40caf0, (uint32_t)esi);
                    uint32_t id = CALL(Card_Kind, x);
                    GAME_VAR(uint16_t, Dialog_Answer) = (uint16_t)id;
                    break;
                }
                esi = esi + 1;
                count = (int)CALL(sub_40cae0);
            } while (esi < count);
        }
    }

    {
        uint32_t e = GAME_VAR(uint32_t, Command_State);
        e = e & 0xffffbfffu;
        GAME_VAR(uint32_t, Command_State) = e;
        return e;
    }
}
