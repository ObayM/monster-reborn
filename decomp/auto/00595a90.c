#include "../types/duel.h"

GAME_FN(0x595a90, CDECLCALL, uint32_t, Ask_SpearCretin, (Effect *effect, Effect *cause))
{
    if (effect->part != 2) {
        return 1;
    }
    return CALL(Ask_GraveCardForBoth, effect, cause);
}
