#include "../decomp.h"

static int32_t Sar32(int32_t x, unsigned n)
{
    uint32_t u = (uint32_t)x;
    if (x < 0) {
        return (int32_t)~((~u) >> n);
    }
    return (int32_t)(u >> n);
}

static void SliceCall(uint32_t mode, uint32_t dst, uint32_t src,
                      uint32_t x, uint32_t y, uint32_t rect,
                      uint32_t extra, uint32_t flags)
{
    uint32_t vtbl = *(uint32_t *)dst;
    if (mode == 0u) {
        CALL_THIS(*(uint32_t *)(vtbl + 0x0c), dst, src, x, y, rect, 0u, flags);
    } else if (mode == 1u) {
        CALL_THIS(*(uint32_t *)(vtbl + 0x08), dst, src, x, y, rect, 0u, flags);
    } else if (mode == 2u) {
        CALL_THIS(*(uint32_t *)(vtbl + 0x20), dst, src, x, y, extra, rect, 0u, flags);
    } else {
        CALL_THIS(*(uint32_t *)(vtbl + 0x4c), dst, src, x, y, rect, 0u, flags);
    }
}

/* Uncovers downward with six shifted lines at the edge. */
GAME_FN(0x551b60, CDECLCALL, uint32_t, Wipe_TornEdge,
        (uint32_t dst, uint32_t src, uint32_t x, uint32_t y,
         uint32_t progress, uint32_t mode, uint32_t extra, uint32_t flags))
{
    int32_t progressSigned = (int32_t)progress;

    if (progressSigned <= 0) {
        return 0;
    }

    if (progressSigned >= 0x100 && (uint32_t)mode <= 3u) {
        uint32_t vtbl = *(uint32_t *)dst;
        switch ((uint32_t)mode) {
        case 0u:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x0c), dst, src, x, y, 0u, 0u, flags);
        case 1u:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x08), dst, src, x, y, 0u, 0u, flags);
        case 2u:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x20), dst, src, x, y, extra, 0u, 0u, flags);
        default:
            return CALL_THIS(*(uint32_t *)(vtbl + 0x4c), dst, src, x, y, 0u, 0u, flags);
        }
    }

    uint32_t widthSlot = src;
    uint32_t heightSlot = progress;
    uint32_t srcVtbl = *(uint32_t *)src;
    CALL_THIS(*(uint32_t *)(srcVtbl + 0x38), src,
              (uint32_t)&widthSlot, (uint32_t)&heightSlot);

    uint32_t width = widthSlot;
    int32_t height = (int32_t)heightSlot;
    int32_t shifted = (int32_t)(progress * heightSlot);
    int32_t edge = Sar32(shifted, 8);
    /* only the first rect is clamped to the height, the slices below use the unclamped edge */
    uint32_t edgeY = (uint32_t)edge;

    uint32_t rect[4];
    uint32_t valid = ((uint32_t)mode <= 3u);

    WIN32(SetRect, (uint32_t)rect, 0u, 0u, width, (uint32_t)(edge <= height ? edge : height));

    if (valid) {
        SliceCall(mode, dst, src, x, y, (uint32_t)rect, extra, flags);
    }

    WIN32(SetRect, (uint32_t)rect, 0u, edgeY, width, edgeY + 1u);
    if (valid) {
        int32_t ws = (int32_t)width;
        int32_t ninth = ws / 9;
        uint32_t sliceY = edgeY + y;
        SliceCall(mode, dst, src, x - (uint32_t)ninth, sliceY,
                  (uint32_t)rect, extra, flags);
    }

    WIN32(SetRect, (uint32_t)rect, 0u, edgeY + 1u, width, edgeY + 2u);
    if (valid) {
        int32_t ws = (int32_t)width;
        int32_t ninth = ws / 9;
        uint32_t sliceY = edgeY + y;
        SliceCall(mode, dst, src, x + (uint32_t)ninth, sliceY + 1u,
                  (uint32_t)rect, extra, flags);
    }

    WIN32(SetRect, (uint32_t)rect, 0u, edgeY + 2u, width, edgeY + 3u);
    if (valid) {
        int32_t ws = (int32_t)width;
        int32_t twice = (int32_t)((uint32_t)ws * 2u);
        int32_t twoNinths = twice / 9;
        uint32_t sliceY = edgeY + y;
        SliceCall(mode, dst, src, x - (uint32_t)twoNinths, sliceY + 2u,
                  (uint32_t)rect, extra, flags);
    }

    WIN32(SetRect, (uint32_t)rect, 0u, edgeY + 3u, width, edgeY + 4u);
    if (valid) {
        int32_t ws = (int32_t)width;
        int32_t twice = (int32_t)((uint32_t)ws * 2u);
        int32_t twoNinths = twice / 9;
        uint32_t sliceY = edgeY + y;
        SliceCall(mode, dst, src, x + (uint32_t)twoNinths, sliceY + 3u,
                  (uint32_t)rect, extra, flags);
    }

    WIN32(SetRect, (uint32_t)rect, 0u, edgeY + 4u, width, edgeY + 5u);
    if (valid) {
        int32_t ws = (int32_t)width;
        int32_t third = ws / 3;
        uint32_t sliceY = edgeY + y;
        SliceCall(mode, dst, src, x - (uint32_t)third, sliceY + 4u,
                  (uint32_t)rect, extra, flags);
    }

    WIN32(SetRect, (uint32_t)rect, 0u, edgeY + 5u, width, edgeY + 6u);
    if (valid) {
        int32_t ws = (int32_t)width;
        int32_t third = ws / 3;
        uint32_t sliceY = edgeY + y;
        SliceCall(mode, dst, src, x + (uint32_t)third, sliceY + 5u,
                  (uint32_t)rect, extra, flags);
    }

    return 0;
}
