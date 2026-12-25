#include "../cards.h"

/* Shuffles the deck of the player the effect belongs to */
GAME_FN(0x584360, CDECLCALL, uint32_t, Run_ShuffleDeck, (Effect *effect)) {
    uint32_t result = (uint32_t)(uintptr_t)effect;
    if (!effect->negated) {
        uint32_t arg = ((uint32_t)(uintptr_t)effect & 0xffff0000u)
                     | (((uint32_t)effect->from << 15) & 0xffffu)
                     | 0x60u;
        result = CALL(Event_Post, arg, 0, 0, 0);
    }
    return result & 0xffff0000u;
}
