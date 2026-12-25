#include "../decomp.h"

/* checks whether a field at offset 0x10 is <= (some computed value + 0x40), preserving upper return bits */
GAME_FN(0x4584a0, THISCALL, uint32_t, BoardEffect_IsBusy, (void *self)) {
    uint32_t v = CALL(BoardEffect_GetEndTime, self);
    uint32_t sum = v + 0x40;
    uint32_t le = ((int32_t)FIELD(uint32_t, self, 0x10) <= (int32_t)sum) ? 1u : 0u;
    return (sum & 0xffffff00u) | (le & 0xffu);
}
