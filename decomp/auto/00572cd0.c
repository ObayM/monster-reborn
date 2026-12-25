#include "../decomp.h"

/* the named card goes from the graveyard onto the top of its owner's deck */
GAME_FN(0x572cd0, CDECLCALL, uint32_t, Command_GraveToDeckTop, (void))
{
    uint32_t player = GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15;
    uint32_t kind = CALL(Card_FromKind, Event_Arg1);
    uint32_t step = Command_State & 0x7f;

    if (step > 1) {
        CALL(Card_ForgetHistory, &Moving_Card);
        CALL(Deck_AddOnTop, player, &Moving_Card);
    }
    if (step > 1 || (step == 1 && !CALL(Grave_GetCard, player, kind, &Moving_Card)))
        return Command_State &= ~0x4000u;

    if (step) {
        uint16_t to = player | 0x1a;
        uint16_t from = player | 0x805c;
        CALL(Grave_RemoveCard, player, &Moving_Card);
        CALL(Command_ShowCardMove, Moving_Card & 0xfff, &from, &to);
    }
    uint32_t state = Command_State;
    return Command_State = (state & ~0x7fu) | ((state + 1) & 0x7f);
}
