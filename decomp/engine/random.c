/* Mersenne Twister */
#include "../decomp.h"

GAME_EMPTY_INIT(0x55c080, Random_StaticInit1)

/* sets a one-time guard bit, then registers Static_DoNothing via Exit_Register */
GAME_FN(0x55c0b0, THISCALL, uint32_t, Random_StaticInit2, (void *self)) {
    (void)self;
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}

/* MT19937-style seeding: fills state[1..0x270] from an LCG (69069), then sets the index past the end */
GAME_FN(0x55c0e0, THISCALL, void, Random_Seed, (uint32_t *state, uint32_t seed)) {
    for (int i = 1; i <= 0x270; i++) {
        uint32_t next = seed * 0x10dcd + 1;
        state[i] = (seed & 0xffff0000) | (next >> 16);
        seed = next * 0x10dcd + 1;
    }
    state[0x271] = 0x270;
}

/* Mersenne Twister genrand: returns the next tempered 32-bit value, regenerating the state when exhausted */
GAME_FN(0x55c140, THISCALL, uint32_t, Random_Next, (uint32_t *state)) {
    const uint32_t *matrix = (const uint32_t *)ADDR(Random_Mag01);
    int32_t index = (int32_t)state[0x271];

    if (index >= 0x270) {
        if (index == 0x271) {
            CALL(Random_Seed, state, 0x1105);
        }
        for (int32_t k = 1; k <= 0xe3; k++) {
            uint32_t y = ((state[k + 1] ^ state[k]) & 0x7fffffff) ^ state[k];
            state[k] = matrix[y & 1] ^ (y >> 1) ^ state[k + 0x18d];
        }
        for (int32_t k = 0xe4; k <= 0x26f; k++) {
            uint32_t y = ((state[k + 1] ^ state[k]) & 0x7fffffff) ^ state[k];
            state[k] = matrix[y & 1] ^ (y >> 1) ^ state[k - 0xe3];
        }
        uint32_t y = ((state[1] ^ state[0x270]) & 0x7fffffff) ^ state[0x270];
        state[0x271] = 0;
        state[0x270] = matrix[y & 1] ^ state[0x18d] ^ (y >> 1);
    }
    uint32_t next = state[0x271] + 1;
    uint32_t x = state[next];
    state[0x271] = next;
    x ^= x >> 11;
    x ^= (x & 0xff3a58adu) << 7;
    x ^= (x & 0xffffdf8cu) << 15;
    return (x >> 18) ^ x;
}
