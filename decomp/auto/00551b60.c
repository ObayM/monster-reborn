#include "../decomp.h"

static int32_t sar32_551b60(int32_t x, unsigned n)
{
    uint32_t u = (uint32_t)x;
    if (x < 0) {
        return (int32_t)~((~u) >> n);
    }
    return (int32_t)(u >> n);
}

static void SliceCall_551b60(uint32_t mode, uint32_t a1, uint32_t a2obj,
                             uint32_t x, uint32_t y, uint32_t rect,
                             uint32_t a7, uint32_t a8)
{
    uint32_t vtbl = *(uint32_t *)a1;
    if (mode == 0u) {
        CALL_THIS(*(uint32_t *)(vtbl + 0x0c), a1, a2obj, x, y, rect, 0u, a8);
    } else if (mode == 1u) {
        CALL_THIS(*(uint32_t *)(vtbl + 0x08), a1, a2obj, x, y, rect, 0u, a8);
    } else if (mode == 2u) {
        CALL_THIS(*(uint32_t *)(vtbl + 0x20), a1, a2obj, x, y, a7, rect, 0u, a8);
    } else {
        CALL_THIS(*(uint32_t *)(vtbl + 0x4c), a1, a2obj, x, y, rect, 0u, a8);
    }
}

/* renders through arg1's virtual methods, using a six-slice path when arg5 is below 256 */
GAME_FN(0x551b60, CDECLCALL, uint32_t, sub_551b60,
        (uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8))
{
    int32_t a5s = (int32_t)a5;

    if (a5s <= 0) {
        return 0;
    }

    if (a5s >= 0x100 && (uint32_t)a6 <= 3u) {
        uint32_t vtbl = *(uint32_t *)a1;
        switch ((uint32_t)a6) {
        case 0u:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x0c), a1, a2, a3, a4, 0u, 0u, a8);
        case 1u:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x08), a1, a2, a3, a4, 0u, 0u, a8);
        case 2u:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x20), a1, a2, a3, a4, a7, 0u, 0u, a8);
        default:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x4c), a1, a2, a3, a4, 0u, 0u, a8);
        }
    }

    uint32_t slot2 = a2;
    uint32_t slot5 = a5;
    uint32_t vtbl2 = *(uint32_t *)a2;
    CALL_THIS(*(uint32_t *)(vtbl2 + 0x38), a2,
              (uint32_t)&slot2, (uint32_t)&slot5);

    uint32_t W = slot2;
    int32_t H = (int32_t)slot5;
    int32_t prod = (int32_t)(a5 * slot5);
    int32_t ytmp = sar32_551b60(prod, 8);
    /* only the first rect is clamped to H, the slices below use the unclamped height */
    uint32_t Yu = (uint32_t)ytmp;

    uint32_t rect[4];
    uint32_t valid = ((uint32_t)a6 <= 3u);

    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), (uint32_t)rect, 0u, 0u, W, (uint32_t)(ytmp <= H ? ytmp : H));

    if (valid) {
        SliceCall_551b60(a6, a1, a2, a3, a4, (uint32_t)rect, a7, a8);
    }

    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), (uint32_t)rect, 0u, Yu, W, Yu + 1u);
    if (valid) {
        int32_t ws = (int32_t)W;
        int32_t q9 = ws / 9;
        uint32_t basedY = Yu + a4;
        SliceCall_551b60(a6, a1, a2, a3 - (uint32_t)q9, basedY,
                         (uint32_t)rect, a7, a8);
    }

    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), (uint32_t)rect, 0u, Yu + 1u, W, Yu + 2u);
    if (valid) {
        int32_t ws = (int32_t)W;
        int32_t q9 = ws / 9;
        uint32_t basedY = Yu + a4;
        SliceCall_551b60(a6, a1, a2, a3 + (uint32_t)q9, basedY + 1u,
                         (uint32_t)rect, a7, a8);
    }

    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), (uint32_t)rect, 0u, Yu + 2u, W, Yu + 3u);
    if (valid) {
        int32_t ws = (int32_t)W;
        int32_t twice = (int32_t)((uint32_t)ws * 2u);
        int32_t q = twice / 9;
        uint32_t basedY = Yu + a4;
        SliceCall_551b60(a6, a1, a2, a3 - (uint32_t)q, basedY + 2u,
                         (uint32_t)rect, a7, a8);
    }

    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), (uint32_t)rect, 0u, Yu + 3u, W, Yu + 4u);
    if (valid) {
        int32_t ws = (int32_t)W;
        int32_t twice = (int32_t)((uint32_t)ws * 2u);
        int32_t q = twice / 9;
        uint32_t basedY = Yu + a4;
        SliceCall_551b60(a6, a1, a2, a3 + (uint32_t)q, basedY + 3u,
                         (uint32_t)rect, a7, a8);
    }

    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), (uint32_t)rect, 0u, Yu + 4u, W, Yu + 5u);
    if (valid) {
        int32_t ws = (int32_t)W;
        int32_t q = ws / 3;
        uint32_t basedY = Yu + a4;
        SliceCall_551b60(a6, a1, a2, a3 - (uint32_t)q, basedY + 4u,
                         (uint32_t)rect, a7, a8);
    }

    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), (uint32_t)rect, 0u, Yu + 5u, W, Yu + 6u);
    if (valid) {
        int32_t ws = (int32_t)W;
        int32_t q = ws / 3;
        uint32_t basedY = Yu + a4;
        SliceCall_551b60(a6, a1, a2, a3 + (uint32_t)q, basedY + 5u,
                         (uint32_t)rect, a7, a8);
    }

    return 0;
}
