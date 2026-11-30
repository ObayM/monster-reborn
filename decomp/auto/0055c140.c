#include "../decomp.h"

/* Mersenne Twister genrand: returns next tempered 32-bit value, regenerating state when exhausted */
GAME_FN(0x55c140, THISCALL, uint32_t, MT_Next_55c140, (uint32_t *a)) {
    const uint32_t *tbl = (const uint32_t *)0x5ece9c;
    int32_t idx = (int32_t)a[0x271];
    uint32_t y, x;
    int32_t k, n;

    if (idx >= 0x270) {
        if (idx == 0x271) {
            CALL_THIS(0x55c0e0, a, 0x1105);
        }
        k = 1;
        for (n = 0xe3; n != 0; n--, k++) {
            y = ((a[k + 1] ^ a[k]) & 0x7fffffff) ^ a[k];
            a[k] = tbl[y & 1] ^ (y >> 1) ^ a[k + 0x18d];
        }
        k = 0xe4;
        for (n = 0x18c; n != 0; n--, k++) {
            y = ((a[k + 1] ^ a[k]) & 0x7fffffff) ^ a[k];
            a[k] = tbl[y & 1] ^ (y >> 1) ^ a[k - 0xe3];
        }
        y = ((a[1] ^ a[0x270]) & 0x7fffffff) ^ a[0x270];
        a[0x271] = 0;
        a[0x270] = tbl[y & 1] ^ a[0x18d] ^ (y >> 1);
    }
    idx = (int32_t)a[0x271] + 1;
    x = a[idx];
    a[0x271] = (uint32_t)idx;
    x ^= x >> 11;
    x ^= (x & 0xff3a58adu) << 7;
    x ^= (x & 0xffffdf8cu) << 15;
    return (x >> 18) ^ x;
}
