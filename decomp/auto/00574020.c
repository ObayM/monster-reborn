#include "../decomp.h"

GAME_FN(0x574020, CDECLCALL, uint32_t, Command_SetDuelFlag, (void))
{
    static const uint8_t bits[] = {16, 17, 19, 18, 3, 2, 4};
    uint32_t which = (Event_Current & 0xfff) - 0x15;
    if (which < 7 && Event_Arg1) Duel_Flags |= 1u << bits[which];
    else if (which < 7) Duel_Flags &= ~(1u << bits[which]);
    return Command_State &= ~0x4000u;
}
