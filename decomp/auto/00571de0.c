#include "../cards.h"

GAME_FN(0x571de0, CDECLCALL, uint32_t, Command_ClearLinks, (void))
{
    PLACE_OF(PLAYER, ARG(1))->link_count = 0;
    return END_COMMAND();
}
