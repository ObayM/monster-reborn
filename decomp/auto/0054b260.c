#include "../decomp.h"

/* evaluates two flag conditions and writes the results to the supplied output bytes */
GAME_FN(0x54b260, THISCALL, uint32_t, MouseState_GetReleases, (uint8_t *self, uint8_t *out_a, uint8_t *out_b)) {
    uint8_t result_b = (self[6] != 0 && self[0xc] == 0) ? 1 : 0;
    out_b[0] = result_b;

    if (self[7] != 0 && self[0xd] == 0) {
        out_a[0] = 1;
        return 1;
    }

    out_a[0] = 0;
    return 0;
}
