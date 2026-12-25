#include "../decomp.h"

GAME_FN(0x5853b0, CDECLCALL, uint32_t, Run_BlastJuggler, (uint8_t *self)) {
    if (FIELD(uint8_t, self, 4) & 4) {
        return 0;
    }
    uint32_t mask = 0;
    uint32_t out = (uint32_t)self;
    for (uint32_t i = 0; i < 2; i++) {
        if (CALL(Effect_TargetIsThere, (uint32_t)self, i, (uint32_t)&out) != 0) {
            if (CALL(Target_BlastJuggler, (uint32_t)self, out) != 0) {
                uint32_t sh = ((out << 4) + ((out >> 8) & 0xffu)) & 31u;
                mask |= 1u << sh;
            }
        }
    }
    uint32_t r = CALL(Field_DestroyBy, (uint32_t)self, mask);
    return r & 0xffff0000u;
}
