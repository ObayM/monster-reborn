#include "../decomp.h"

/* MT19937-style seeding: fills state[1..0x270] using an LCG (69069), sets index to 0x270 */
GAME_FN(0x55c0e0, THISCALL, void, Mt_Seed_55c0e0, (uint32_t *self, uint32_t seed)) {
    uint32_t *p = self;
    int n = 0x270;
    do {
        uint32_t t;
        p++;
        *p = seed & 0xffff0000u;
        t = seed * 0x10dcdu + 1u;
        *p = *p | (t >> 16);
        n--;
        seed = t * 0x10dcdu + 1u;
    } while (n != 0);
    self[0x271] = 0x270;
}
