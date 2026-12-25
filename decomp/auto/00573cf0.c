#include "../cards.h"

/* Sets or clears the "may use" flag of the place the command names, or of the attacker's card */
GAME_FN(0x573cf0, CDECLCALL, uint32_t, Command_SetEffectReady, (void))
{
    uint32_t player = GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15, place = Event_Arg1,
             target = place + Event_Arg3, battle = GAME_VAR(uint16_t, ADDR(Battle_State));
    Place *spot = (Place *)(ADDR(Place_Card) + player * SIDE + target * sizeof(Place));
    /* past the table: the attacker's card if this names its place, else the dummy place after it */
    if (target > 10)
        spot = (Place *)(player == (battle & 1) && place == (battle >> 8 & 7)
                             ? ADDR(Battle_AttackerCard) : ADDR(Battle_TargetCard));
    spot->flags = (spot->flags & 0xfdff) | (GAME_VAR(uint8_t, ADDR(Event_Arg2)) & 1) << 9;
    return Command_State &= ~0x4000u;
}
