#include "../decomp.h"

/* updates a status flag after forwarding packed display parameters to another routine */
GAME_FN(0x407b30, CDECLCALL, uint32_t, Command_ShowFusionMark, (void)) {
    uint32_t arg1 = (Event_Current & 0xffff) >> 15;
    uint32_t arg2 = Event_Arg1;
    uint32_t arg3 = Event_Arg2 & 0xffff;
    uint32_t v;

    CALL(PlaceMarks_AddFusion, arg1, arg2, arg3);

    v = Command_State;
    v &= 0xffffbfff;
    Command_State = v;
    return v;
}
