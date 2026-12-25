#include "../decomp.h"

/* Marks a pending slot as handled: sets flags in the per-side/per-slot tables, calls the update routine, and clears the pending bit. */
GAME_FN(0x573c30, CDECLCALL, void, sub_573c30, (void)) {
    uint32_t edi = (GAME_VAR(uint32_t, Event_Current) & 0xffff) >> 15;
    uint32_t ebx = GAME_VAR(uint16_t, Event_Arg1);
    uint32_t side = edi & 1;
    uint32_t esi = side * 0xd44;
    uint32_t off = ebx * 0x90 + esi;
    uint32_t flags = GAME_VAR(uint8_t, Event_Arg2);
    uint32_t v;

    if (flags & 1) {
        v = FIELD(uint32_t, (void *)Place_Card, off);
        v |= 0x4000;
        FIELD(uint32_t, (void *)Place_Card, off) = v;
    }
    v = FIELD(uint32_t, (void *)Place_State, off);
    if (GAME_VAR(uint8_t, Event_Arg2) & 4)
        v |= 8;
    else
        v |= 0x10000;
    FIELD(uint32_t, (void *)Place_State, off) = v;

    CALL(Place_SetFlag, edi, ebx, 1, 0);

    {
        uint32_t al = GAME_VAR(uint8_t, Duel_Phase);
        if ((al & 0xe) == 6 && edi == (al & 1)) {
            uint16_t m = (uint16_t)~(1u << (ebx & 31));
            FIELD(uint16_t, (void *)Player_Attacked, esi) &= m;
        }
    }
    GAME_VAR(uint32_t, Command_State) &= 0xffffbfffu;
}
