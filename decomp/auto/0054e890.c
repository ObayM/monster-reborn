#include "../decomp.h"

static uint32_t Vtbl_54e890(uint32_t obj, uint32_t off) {
    return *(uint32_t *)(*(uint32_t *)obj + off);
}

/* arithmetic shift right by one, the way the original halves the jitter range */
static int32_t Sar_54e890(int32_t v) {
    uint32_t u = (uint32_t)v;
    return (int32_t)((u >> 1) | (u & 0x80000000u));
}

/* blits scanlines of a source surface onto a destination surface with random horizontal jitter */
GAME_FN(0x54e890, CDECLCALL, uint32_t, Wipe_JitterRows,
        (uint32_t dst, uint32_t src, int32_t x0, int32_t y0,
         int32_t widthLimit, int32_t mode, uint32_t extra, uint32_t arg8)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    int32_t limit = *(int32_t *)(frame + 0x38);
    if (limit <= 0) return 0;

    int32_t modeValue = *(int32_t *)(frame + 0x3c);
    if (limit >= 0x100 && (uint32_t)modeValue <= 3u) {
        uint32_t dstv = *(uint32_t *)(frame + 0x28);
        uint32_t srcv = *(uint32_t *)(frame + 0x2c);
        int32_t x0v = *(int32_t *)(frame + 0x30);
        int32_t y0v = *(int32_t *)(frame + 0x34);
        uint32_t extv = *(uint32_t *)(frame + 0x40);
        uint32_t a8 = *(uint32_t *)(frame + 0x44);
        /* at full width there is nothing to jitter, so one blit does everything */
        switch ((uint32_t)modeValue) {
        case 0: return CALL_THIS(Vtbl_54e890(dstv, 0x0c), dstv, srcv, x0v, y0v, 0u, 0u, a8);
        case 1: return CALL_THIS(Vtbl_54e890(dstv, 0x08), dstv, srcv, x0v, y0v, 0u, 0u, a8);
        case 2: return CALL_THIS(Vtbl_54e890(dstv, 0x20), dstv, srcv, x0v, y0v, extv, 0u, 0u, a8);
        case 3: return CALL_THIS(Vtbl_54e890(dstv, 0x4c), dstv, srcv, x0v, y0v, 0u, 0u, a8);
        }
    }

    /* ask the source surface for its width and height */
    uint32_t srcv = *(uint32_t *)(frame + 0x2c);
    CALL_THIS(Vtbl_54e890(srcv, 0x38), srcv,
              (uint32_t)(frame + 0x10), (uint32_t)(frame + 0x04));

    int32_t count = *(int32_t *)(frame + 0x04);
    *(int32_t *)(frame + 0x38) = 0;
    if (count <= 0) return 0;

    uint32_t dstv = *(uint32_t *)(frame + 0x28);
    int32_t y = *(int32_t *)(frame + 0x34);
    int32_t width = (int32_t)(0x100u - (uint32_t)limit);
    int32_t half = Sar_54e890(width);
    *(int32_t *)(frame + 0x08) = width;
    *(int32_t *)(frame + 0x0c) = half;
    *(int32_t *)(frame + 0x34) = (int32_t)(1u - (uint32_t)y);

    for (;;) {
        int32_t div = *(int32_t *)(frame + 0x08);
        int32_t r = (int32_t)CALL(Rand_Next);
        int32_t rem = r % div;
        int32_t halfv = *(int32_t *)(frame + 0x0c);
        int32_t jitter = (int32_t)((uint32_t)rem - (uint32_t)halfv);

        int32_t bottom = (int32_t)((uint32_t)(*(int32_t *)(frame + 0x34)) + (uint32_t)y);
        int32_t right = *(int32_t *)(frame + 0x10);
        int32_t top = *(int32_t *)(frame + 0x38);
        WIN32(SetRect, (uint32_t)(frame + 0x14),
                 0u, (uint32_t)top, (uint32_t)right, (uint32_t)bottom);

        int32_t m = *(int32_t *)(frame + 0x3c);
        if ((uint32_t)m <= 3u) {
            int32_t x = (int32_t)((uint32_t)jitter + (uint32_t)(*(int32_t *)(frame + 0x30)));
            uint32_t a8 = *(uint32_t *)(frame + 0x44);
            uint32_t extv = *(uint32_t *)(frame + 0x40);
            uint32_t src2 = *(uint32_t *)(frame + 0x2c);
            switch ((uint32_t)m) {
            case 0: CALL_THIS(Vtbl_54e890(dstv, 0x0c), dstv, src2, x, y, (uint32_t)(frame + 0x14), 0u, a8); break;
            case 1: CALL_THIS(Vtbl_54e890(dstv, 0x08), dstv, src2, x, y, (uint32_t)(frame + 0x14), 0u, a8); break;
            case 2: CALL_THIS(Vtbl_54e890(dstv, 0x20), dstv, src2, x, y, extv, (uint32_t)(frame + 0x14), 0u, a8); break;
            case 3: CALL_THIS(Vtbl_54e890(dstv, 0x4c), dstv, src2, x, y, (uint32_t)(frame + 0x14), 0u, a8); break;
            }
        }

        int32_t next_i = *(int32_t *)(frame + 0x38) + 1;
        y = (int32_t)((uint32_t)y + 1u);
        *(int32_t *)(frame + 0x38) = next_i;
        if (!(next_i < *(int32_t *)(frame + 0x04))) break;
    }
    return 0;
}
