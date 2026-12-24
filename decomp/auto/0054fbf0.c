#include "../decomp.h"

static int32_t sar32_54fbf0(int32_t v, unsigned n) {
    if (v >= 0) return (int32_t)((uint32_t)v >> n);
    return (int32_t)~((~(uint32_t)v) >> n);
}

/* clipped blit/copy with a fast path for large counts */
GAME_FN(0x54fbf0, CDECLCALL, uint32_t, sub_54fbf0,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4,
         uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8)) {
    uint32_t obj1 = p1;
    uint32_t obj2 = p2;
    int32_t count = (int32_t)p5;

    if (count <= 0) return 0;

    if (count >= 0x100 && p6 <= 3u) {
        uint32_t vt = *(uint32_t *)obj1;
        switch (p6) {
        case 0:
            return CALL_THIS(*(uint32_t *)(vt + 0x0c), obj1, obj2, p3, p4, 0, 0, p8);
        case 1:
            return CALL_THIS(*(uint32_t *)(vt + 0x08), obj1, obj2, p3, p4, 0, 0, p8);
        case 2:
            return CALL_THIS(*(uint32_t *)(vt + 0x20), obj1, obj2, p3, p4, p7, 0, 0, p8);
        case 3:
            return CALL_THIS(*(uint32_t *)(vt + 0x4c), obj1, obj2, p3, p4, 0, 0, p8);
        }
    }

    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t vt2 = *(uint32_t *)obj2;
    CALL_THIS(*(uint32_t *)(vt2 + 0x38), obj2,
              (uint32_t)(frame + 0x30), (uint32_t)(frame + 0x24));

    int32_t A = (int32_t)*(uint32_t *)(frame + 0x24);
    int32_t B = (int32_t)*(uint32_t *)(frame + 0x30);
    int32_t E = (A > B) ? A : B;

    uint32_t prod = (uint32_t)E * (uint32_t)count;
    int32_t q = sar32_54fbf0((int32_t)prod, 8);

    *(int32_t *)(frame + 0x04) = q;
    *(int32_t *)(frame + 0x08) = q;

    int32_t half_q = sar32_54fbf0(q, 1);
    int32_t x = (int32_t)((uint32_t)sar32_54fbf0(B, 1) - (uint32_t)half_q);
    int32_t y = (int32_t)((uint32_t)sar32_54fbf0(A, 1) - (uint32_t)half_q);

    if (x < 0) x = 0;
    if (y < 0) y = 0;

    int32_t w;
    if ((int32_t)((uint32_t)x + (uint32_t)q) > B)
        w = (int32_t)((uint32_t)B - (uint32_t)x);
    else
        w = *(int32_t *)(frame + 0x04);

    int32_t h;
    if ((int32_t)((uint32_t)q + (uint32_t)y) > A)
        h = (int32_t)((uint32_t)A - (uint32_t)y);
    else
        h = *(int32_t *)(frame + 0x08);

    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac),
             (uint32_t)(frame + 0x0c),
             (uint32_t)x,
             (uint32_t)y,
             (uint32_t)((uint32_t)x + (uint32_t)w),
             (uint32_t)((uint32_t)y + (uint32_t)h));

    if (p6 > 3u) return 0;

    uint32_t vt1 = *(uint32_t *)obj1;
    uint32_t left = (uint32_t)x + p3;
    uint32_t top = (uint32_t)y + p4;
    uint32_t rect = (uint32_t)(frame + 0x0c);

    switch (p6) {
    case 0:
        CALL_THIS(*(uint32_t *)(vt1 + 0x0c), obj1, obj2, left, top, rect, 0, p8);
        return 0;
    case 1:
        CALL_THIS(*(uint32_t *)(vt1 + 0x08), obj1, obj2, left, top, rect, 0, p8);
        return 0;
    case 2:
        CALL_THIS(*(uint32_t *)(vt1 + 0x20), obj1, obj2, left, top, p7, rect, 0, p8);
        return 0;
    case 3:
        CALL_THIS(*(uint32_t *)(vt1 + 0x4c), obj1, obj2, left, top, rect, 0, p8);
        return 0;
    }
    return 0;
}
