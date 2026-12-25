#include "../types/duel.h"

/* Penguin Soldier: returns up to two of its targets to their owners' hands */
GAME_FN(0x5861f0, CDECLCALL, uint16_t, Run_PenguinSoldier, (Effect *effect))
{
    /* the target lookup writes its result into the argument slot, so the effect is kept in a copy */
    Effect *self = effect;
    uint32_t flags = self->flags;    /* 0x4: negated, 0xe000: how many targets were picked */

    if ((flags & 0x4) != 0)
        return 0;

    uint32_t mask = 0;
    if ((flags & 0xe000) != 0) {
        uint32_t *spot_out = (uint32_t *)&effect;
        int32_t target = 0;
        do {
            if (target >= 2)
                break;
            if (CALL(Effect_TargetIsThere, self, target, spot_out) != 0) {
                uint32_t spot = *spot_out;
                /* one bit per target: 16 * its player + its place */
                uint32_t bit = (((spot >> 8) & 0xff) + (spot << 4)) & 0x1f;
                mask |= 1u << bit;
            }
            target++;
        } while (target < (int32_t)(self->flags >> 13));
    }

    CALL(Field_ReturnToHandBy, self, mask);
    return 0;
}
