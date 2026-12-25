#include "../decomp.h"

/* MT19937-style seeding: fills state[1..0x270] from an LCG (69069), then sets the index past the end */
GAME_FN(0x55c0e0, THISCALL, void, Random_Seed, (uint32_t *state, uint32_t seed)) {
    for (int i = 1; i <= 0x270; i++) {
        uint32_t next = seed * 0x10dcd + 1;
        state[i] = (seed & 0xffff0000) | (next >> 16);
        seed = next * 0x10dcd + 1;
    }
    state[0x271] = 0x270;
}
