#include "../types/duel.h"

/* The Reverse Trap card: it sets DUEL_FLAG_REVERSED unless the effect was negated. */
GAME_FN(0x586b10, CDECLCALL, uint32_t, Run_ReverseTrap, (Effect *effect)) {
    if (effect->negated)
        return (uint32_t)(uintptr_t)effect & 0xffff0000;
    return CALL(Duel_ChangeFlag, DUEL_FLAG_REVERSED, 1) & 0xffff0000;
}
