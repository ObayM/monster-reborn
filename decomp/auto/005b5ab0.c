#include "../types/duel.h"

/* not a second copy of it */
GAME_FN(0x5b5ab0, CDECLCALL, uint32_t, Cpu_WantsOneEquip, (Effect *effect, uint32_t kind)) {
    if (CALL(Cpu_HasNoCopyOut, effect, kind) && CALL(Cpu_WantsEquip, effect, kind))
        return 1;
    return 0;
}
