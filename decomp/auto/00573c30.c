#include "../decomp.h"

GAME_FN(0x573c30, CDECLCALL, void, Command_MarkSummoned, (void)) {
    uint32_t edi = (Event_Current & 0xffff) >> 15;
    uint32_t ebx = Event_Arg1;
    uint32_t side = edi & 1;
    uint32_t esi = side * 0xd44;
    uint32_t off = ebx * 0x90 + esi;
    uint32_t flags = GAME_VAR(uint8_t, ADDR(Event_Arg2));
    uint32_t v;

    if (flags & 1) {
        v = FIELD(uint32_t, (void *)ADDR(Place_Card), off);
        v |= 0x4000;
        FIELD(uint32_t, (void *)ADDR(Place_Card), off) = v;
    }
    v = FIELD(uint32_t, (void *)ADDR(Place_State), off);
    if (GAME_VAR(uint8_t, ADDR(Event_Arg2)) & 4)
        v |= 8;
    else
        v |= 0x10000;
    FIELD(uint32_t, (void *)ADDR(Place_State), off) = v;

    CALL(Place_SetFlag, edi, ebx, 1, 0);

    {
        uint32_t al = Duel_Phase;
        if ((al & 0xe) == 6 && edi == (al & 1)) {
            uint16_t m = (uint16_t)~(1u << (ebx & 31));
            FIELD(uint16_t, (void *)ADDR(Player_Attacked), esi) &= m;
        }
    }
    Command_State &= 0xffffbfffu;
}
