#include "../cards.h"

/* adds the chain mark; the command waits five steps for it, or ends at once if there was nothing to add */
GAME_FN(0x408a40, CDECLCALL, void, Command_AddChainMark, (void))
{
    if (STEP == 0 && !CALL(ChainMarks_AddLink, PLAYER, ARG(1), ARG(2)))
        END_COMMAND();
    NEXT_STEP();
    if (STEP >= 5)
        END_COMMAND();
}
