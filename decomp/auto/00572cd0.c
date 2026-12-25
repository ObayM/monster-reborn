#include "../decomp.h"

/* finds a card with 56cac0, shows it moving and puts it where 568c00 does */
GAME_FN(0x572cd0, CDECLCALL, uint32_t, Command_572cd0, (void))
{
    uint32_t player = GAME_VAR(uint16_t, Event_Current) >> 15, id = CALL(Card_FromKind, GAME_VAR(uint16_t, Event_Arg1)), step = GAME_VAR(uint32_t, Command_State) & 0x7f;
    if (step > 1) { CALL(MaskFlags_5674a0, 0xa558b0); CALL(Stack_Push, player, 0xa558b0); }
    if (step > 1 || step == 1 && !CALL(sub_56cac0, player, id, 0xa558b0)) return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
    if (step) { uint16_t to = player | 0x1a, from = player | 0x805c; CALL(sub_56c870, player, 0xa558b0); CALL(Command_ShowCardMove, GAME_VAR(uint32_t, Card_Moving) & 0xfff, &from, &to); }
    uint32_t state = GAME_VAR(uint32_t, Command_State);
    return GAME_VAR(uint32_t, Command_State) = (state & ~0x7fu) | ((state + 1) & 0x7f);
}
