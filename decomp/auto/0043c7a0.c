#include "../decomp.h"

/* hit test: is point (x,y) inside the object's on-screen rect, with margin based on field 0xb8 */
GAME_FN(0x43c7a0, THISCALL, uint32_t, sub_43c7a0, (uint8_t *self, int32_t x, int32_t y)) {
    int32_t n = FIELD(int32_t, self, 0xb8);
    if (n == 0) return 0;
    uint32_t flags = FIELD(uint16_t, self, 0x24);
    uint32_t a = flags & 1;
    uint32_t b = (flags >> 1) & 0x1f;
    uint32_t lo, hi;
    __asm__ volatile("push $0; push %4; push %3; call *%2; add $12, %%esp"
                     : "=a"(lo), "=d"(hi)
                     : "r"(0x45c280), "r"(a), "r"(b)
                     : "ecx", "memory", "cc");
    int32_t w = GAME_VAR(int32_t, 0x5f3004);
    int32_t h = GAME_VAR(int32_t, 0x5f3008);
    int32_t m;
    if (n < 0x28) {
        int32_t t = n - 1;
        t += (t >> 31) & 3;
        m = t >> 2;
    } else {
        m = 10;
    }
    int32_t cx = (int32_t)lo, cy = (int32_t)hi;
    int32_t hw = w / 2;
    int32_t right;
    uint32_t e;
    if (cx > 0x190) {
        if (cx - hw > x) return hw & ~0xffu;
        right = cx + hw + m;
    } else {
        if (cx - hw - m > x) return hw & ~0xffu;
        right = cx + hw;
    }
    if (x >= right) return (uint32_t)right & ~0xffu;
    int32_t hh = h / 2;
    if (cy - hh - m > y) return hh & ~0xffu;
    e = (uint32_t)(cy + hh);
    if (y >= (int32_t)e) return e & ~0xffu;
    return (e & ~0xffu) | 1;
}
