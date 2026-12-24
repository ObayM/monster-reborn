#include "../decomp.h"

static int32_t Asr32_450fd0(int32_t v, unsigned n) {
    uint32_t u, r;
    if (n == 0) return v;
    u = (uint32_t)v;
    r = u >> n;
    if (v < 0) r |= ~0u << (32u - n);
    return (int32_t)r;
}

static int32_t Mul32_450fd0(int32_t a, int32_t b) {
    return (int32_t)((uint32_t)a * (uint32_t)b);
}

/* draws the radial ring and then blends the selected sprite through the draw routine */
GAME_FN(0x450fd0, THISCALL, uint32_t, sub_450fd0, (uint8_t *self, uint8_t *arg)) {
    uint32_t local10 = 0;
    uint32_t out14 = 0;
    uint32_t out18 = 0;

    uint32_t obj70 = FIELD(uint32_t, self, 0x70);
    uint32_t vt70 = FIELD(uint32_t, (uint8_t *)obj70, 0);
    uint32_t fn70 = FIELD(uint32_t, (uint8_t *)vt70, 0);
    CALL_THIS(fn70, (uint8_t *)obj70, &local10);

    uint32_t vt20 = FIELD(uint32_t, self + 0x20, 0);
    uint32_t fn20 = FIELD(uint32_t, (uint8_t *)vt20, 8);
    CALL_THIS(fn20, self + 0x20, local10, 0xffffffffu);

    uint32_t arr48 = FIELD(uint32_t, self, 0x48);
    FIELD(uint32_t, (uint8_t *)arr48, local10 * 4u) = 0;

    uint32_t ptr80 = FIELD(uint32_t, self, 0x80);
    uint32_t objSel = FIELD(uint32_t, (uint8_t *)ptr80, local10 * 8u + 4u);
    uint32_t vtSel0 = FIELD(uint32_t, (uint8_t *)objSel, 0);
    uint32_t fnSel0 = FIELD(uint32_t, (uint8_t *)vtSel0, 0x38);
    CALL_THIS(fnSel0, (uint8_t *)objSel, &out18, &out14);

    int32_t angle = (int32_t)FIELD(uint32_t, self, 0x10);
    int32_t scale = angle / 8;

    for (int32_t i = 0; i < 0xa00; i += 0x200) {
        uint32_t vtArg = FIELD(uint32_t, arg, 0);
        int32_t u = i / 5;
        uint8_t al = FIELD(uint8_t, self, 0x10);
        uint32_t packed = ((uint32_t)u & 0xffffff00u) |
                          (uint32_t)(uint8_t)(0xffu - (uint32_t)al);

        uint32_t idx1 = ((uint32_t)(u - 0x80)) & 0x1ffu;
        uint32_t idx2 = ((uint32_t)u) & 0x1ffu;
        int32_t t1 = ((const int32_t *)0xa52ee8)[idx1];
        int32_t t2 = ((const int32_t *)0xa52ee8)[idx2];
        int32_t term1 = Asr32_450fd0(Mul32_450fd0(t1, scale), 16);
        int32_t term2 = Asr32_450fd0(Mul32_450fd0(t2, scale), 16);

        uint32_t y = FIELD(uint32_t, self, 0x18) + (uint32_t)term1 -
                     (uint32_t)((int32_t)out14 / 2);
        uint32_t x = FIELD(uint32_t, self, 0x14) + (uint32_t)term2 -
                     (uint32_t)((int32_t)out18 / 2);

        uint32_t fnArg = FIELD(uint32_t, (uint8_t *)vtArg, 0xac);
        CALL_THIS(fnArg, arg, objSel, x, y, packed, 0u, 0u, 0u);
    }

    uint16_t flags = FIELD(uint16_t, self, 0x1c);
    uint32_t selected;
    if (((uint8_t)flags & 0x3e) == 0x16) {
        uint32_t f = (uint32_t)flags;
        uint32_t g = (uint32_t)GAME_VAR(uint8_t, 0xa54e5c);
        uint32_t bit = ((~g) & 1u) ^ ((~f) & 1u);
        uint32_t id = ((f >> 14) & 1u) + bit * 2u;
        uint32_t param = id * 0x5au;
        selected = CALL_THIS(0x41f130, self + 0xac, param);
    } else {
        uint32_t f = (uint32_t)flags;
        uint32_t g = (uint32_t)GAME_VAR(uint8_t, 0xa54e5c);
        uint32_t bit = ((~g) & 1u) ^ ((~f) & 1u);
        uint32_t id = ((f >> 14) & 1u) + bit * 2u;
        uint32_t param = id * 0x5au;
        selected = CALL_THIS(0x41f2e0, self + 0xac, param);
    }

    uint32_t vtSel = FIELD(uint32_t, (uint8_t *)selected, 0);
    uint32_t fnSel = FIELD(uint32_t, (uint8_t *)vtSel, 0x38);
    CALL_THIS(fnSel, (uint8_t *)selected, &out18, &out14);

    int32_t angle2 = (int32_t)FIELD(uint32_t, self, 0x10) / 2;
    uint32_t idxFinal = ((uint32_t)(angle2 - 0x80)) & 0x1ffu;
    uint32_t centerY = FIELD(uint32_t, self, 0x18);
    int32_t tv = ((const int32_t *)0xa52ee8)[idxFinal];
    uint32_t alpha = 0x100u - (uint32_t)Asr32_450fd0(tv, 8);
    uint32_t cy = centerY - (uint32_t)((int32_t)out14 / 2);
    uint32_t centerX = FIELD(uint32_t, self, 0x14);
    uint32_t cx = centerX - (uint32_t)((int32_t)out18 / 2);

    return CALL_CDECL(0x558fb0, arg, selected, cx, cy, alpha, 0u, 0xffu, 0u);
}
