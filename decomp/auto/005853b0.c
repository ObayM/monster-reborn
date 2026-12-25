#include "../types/duel.h"

/* destroys the card each of its two targets points at, as one bit each in a mask */
GAME_FN(0x5853b0, CDECLCALL, uint32_t, Run_BlastJuggler, (Effect *self)) {
    if (self->negated)
        return 0;

    uint32_t mask = 0;
    uint32_t spot = (uint32_t)self;
    for (uint32_t target = 0; target < 2; target++) {
        if (CALL(Effect_TargetIsThere, self, target, &spot) && CALL(Target_BlastJuggler, self, spot))
            mask |= 1u << (((spot << 4) + ((spot >> 8) & 0xffu)) & 31u);
    }
    return CALL(Field_DestroyBy, self, mask) & 0xffff0000u;
}
