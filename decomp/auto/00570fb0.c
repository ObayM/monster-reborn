#include "../cards.h"

GAME_FN(0x570fb0, CDECLCALL, uint32_t, Command_ClearPlace, (void))
{
    uint32_t player = PLAYER;
    PLACE_OF(player, Event_Arg1)->card.word &= 0xfffff000u;
    return END_COMMAND();
}
