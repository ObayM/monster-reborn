#include "../cards.h"

/* resumes the chain mark, then waits until its animation is over */
GAME_FN(0x408ab0, CDECLCALL, uint32_t, Command_ResolveChainMark, (void))
{
    if (STEP == 0) {
        CALL(ChainMarks_ResumeLink, PLAYER, ARG(1), ARG(2));
        NEXT_STEP();
        return Command_State;
    }

    uint32_t animating = CALL(ChainMarks_IsAnimating);
    if (animating == 0) {
        END_COMMAND();
        return Command_State;
    }
    return animating;
}
