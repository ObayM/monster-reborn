#include "../decomp.h"

typedef struct {
    int32_t left;   /* 0x00 */
    int32_t top;    /* 0x04 */
    int32_t right;  /* 0x08 */
    int32_t bottom; /* 0x0c */
} ScanRect;
_Static_assert(offsetof(ScanRect, top) == 4 && offsetof(ScanRect, right) == 8 && offsetof(ScanRect, bottom) == 0xc, "ScanRect");

static uint32_t Vtbl_54e890(uint32_t obj, uint32_t off) {
    return *(uint32_t *)(*(uint32_t *)obj + off);
}

static int32_t Sar1_54e890(int32_t v) {
    uint32_t u = (uint32_t)v;
    return (int32_t)((u >> 1) | (u & 0x80000000u));
}

/* blits scanlines of a source surface onto a destination surface with random horizontal jitter */
GAME_FN(0x54e890, CDECLCALL, uint32_t, sub_54e890, (uint32_t dst, uint32_t src, int32_t x0, int32_t y0, int32_t widthLimit, int32_t mode, uint32_t extra, uint32_t arg8)) {
    if (widthLimit <= 0) return 0;

    if (widthLimit >= 0x100 && (uint32_t)mode <= 3u) {
        switch ((uint32_t)mode) {
        case 0: return CALL_THIS(Vtbl_54e890(dst, 0x0c), dst, src, x0, y0, 0u, 0u, arg8);
        case 1: return CALL_THIS(Vtbl_54e890(dst, 0x08), dst, src, x0, y0, 0u, 0u, arg8);
        case 2: return CALL_THIS(Vtbl_54e890(dst, 0x20), dst, src, x0, y0, extra, 0u, 0u, arg8);
        case 3: return CALL_THIS(Vtbl_54e890(dst, 0x4c), dst, src, x0, y0, 0u, 0u, arg8);
        }
    }

    int32_t right;
    int32_t count;
    CALL_THIS(Vtbl_54e890(src, 0x38), src, &right, &count);

    int32_t i = 0;
    if (count <= 0) return 0;

    int32_t width = (int32_t)(0x100u - (uint32_t)widthLimit);
    int32_t half = Sar1_54e890(width);
    int32_t bottomBase = (int32_t)(1u - (uint32_t)y0);
    int32_t y = y0;

    for (;;) {
        int32_t r = (int32_t)CALL_CDECL(0x5c3c02);
        int32_t rem = r % width;
        int32_t jitter = (int32_t)((uint32_t)rem - (uint32_t)half);

        ScanRect rect;
        CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), &rect, 0, i, right,
                 (int32_t)((uint32_t)bottomBase + (uint32_t)y));

        uint32_t m = (uint32_t)mode;
        if (m <= 3u) {
            int32_t x = (int32_t)((uint32_t)jitter + (uint32_t)x0);
            switch (m) {
            case 0: CALL_THIS(Vtbl_54e890(dst, 0x0c), dst, src, x, y, &rect, 0u, arg8); break;
            case 1: CALL_THIS(Vtbl_54e890(dst, 0x08), dst, src, x, y, &rect, 0u, arg8); break;
            case 2: CALL_THIS(Vtbl_54e890(dst, 0x20), dst, src, x, y, extra, &rect, 0u, arg8); break;
            case 3: CALL_THIS(Vtbl_54e890(dst, 0x4c), dst, src, x, y, &rect, 0u, arg8); break;
            }
        }

        i++;
        y = (int32_t)((uint32_t)y + 1u);
        if (!(i < count)) break;
    }
    return 0;
}
