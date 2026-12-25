#include "../decomp.h"

/* Initializes three 16-bit card IDs from data words and clears bit 14 of a status flag. */
GAME_FN(0x408210, CDECLCALL, uint32_t, InitCardIDs_408210, (void)) {
    uint32_t r;
    uint16_t w;

    w = GAME_VAR(uint16_t, Event_Arg1);
    r = CALL(Card_FromKind, (uint32_t)w);

    w = GAME_VAR(uint16_t, Event_Arg2);
    r &= 0xffffu;
    GAME_VAR(uint32_t, 0x005f25d8) = r;
    r = CALL(Card_FromKind, (uint32_t)w);

    w = GAME_VAR(uint16_t, Event_Arg3);
    r &= 0xffffu;
    GAME_VAR(uint32_t, 0x005f25dc) = r;
    r = CALL(Card_FromKind, (uint32_t)w);

    r &= 0xffffu;
    GAME_VAR(uint32_t, 0x005f25e0) = r;

    r = GAME_VAR(uint32_t, Command_State);
    r &= 0xffffbfffu;
    GAME_VAR(uint32_t, Command_State) = r;
    return r;
}
