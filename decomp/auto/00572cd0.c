#include "../decomp.h"

GAME_FN(0x572cd0, CDECLCALL, uint32_t, Command_GraveToDeckTop, (void))
{
    uint32_t player = GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15, id = CALL(Card_FromKind, Event_Arg1), step = Command_State & 0x7f;
    if (step > 1) { CALL(Card_ForgetHistory, 0xa558b0); CALL(Deck_AddOnTop, player, 0xa558b0); }
    if (step > 1 || step == 1 && !CALL(Grave_GetCard, player, id, 0xa558b0)) return Command_State &= ~0x4000u;
    if (step) { uint16_t to = player | 0x1a, from = player | 0x805c; CALL(Grave_RemoveCard, player, 0xa558b0); CALL(Command_ShowCardMove, Moving_Card & 0xfff, &from, &to); }
    uint32_t state = Command_State;
    return Command_State = (state & ~0x7fu) | ((state + 1) & 0x7f);
}
