#include "../decomp.h"

typedef struct TileRect_558600 {
    int32_t f0; /* 0x00 */
    int32_t f1; /* 0x04 */
    int32_t f2; /* 0x08 */
    int32_t f3; /* 0x0c */
} TileRect_558600;
_Static_assert(offsetof(TileRect_558600, f1) == 4 &&
               offsetof(TileRect_558600, f2) == 8 &&
               offsetof(TileRect_558600, f3) == 0xc, "TileRect_558600");

static int32_t Sar8_558600(uint32_t v) {
    return (int32_t)((v >> 8) | ((v & 0x80000000u) ? 0xff000000u : 0u));
}

/* draws a run of tiles, using either a direct surface call or a tiled loop */
GAME_FN(0x558600, CDECLCALL, uint32_t, sub_558600,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, int32_t p5,
         uint32_t p6, int32_t p7, uint32_t p8, int32_t p9, uint32_t p10)) {
    if (p5 <= 0) {
        return 0;
    }

    if (p5 >= 0x100) {
        uint32_t sel = (uint32_t)p7;
        if (sel <= 3) {
            uint32_t vt = *(uint32_t *)p2;
            switch (sel) {
            case 0:
                return CALL_THIS(*(uint32_t *)(vt + 0x0c), p2,
                                 p1, p3, p4, 0u, 0u, p10);
            case 1:
                return CALL_THIS(*(uint32_t *)(vt + 0x08), p2,
                                 p1, p3, p4, 0u, 0u, p10);
            case 2:
                return CALL_THIS(*(uint32_t *)(vt + 0x20), p2,
                                 p1, p3, p4, p8, 0u, 0u, p10);
            case 3:
                return CALL_THIS(*(uint32_t *)(vt + 0x4c), p2,
                                 p1, p3, p4, 0u, 0u, p10);
            }
        }
    }

    int32_t outA = (int32_t)p1;
    int32_t outB = 0;
    uint32_t vt1 = *(uint32_t *)p1;
    CALL_THIS(*(uint32_t *)(vt1 + 0x38), p1, &outA, &outB);

    TileRect_558600 rect;
    rect.f1 = 0;

    int32_t A = outA;
    int32_t d = p9;
    int32_t num = (int32_t)((uint32_t)A + (uint32_t)d + 1u);
    int32_t Q = num / d;

    uint32_t prod = ((uint32_t)Q + (uint32_t)d) * (uint32_t)p5;
    uint32_t adj = prod + ((prod & 0x80000000u) ? 255u : 0u);
    int32_t step = Sar8_558600(adj);

    rect.f3 = outB;

    if (Q <= 0) {
        return 0;
    }

    int32_t counter = 0;
    int32_t remaining = step;
    int32_t offset = 0;

    for (;;) {
        if (counter >= step) {
            return 0;
        }

        int32_t chunk = remaining;
        if (chunk > d) {
            chunk = d;
        }

        int32_t left = offset;
        int32_t right;
        if ((p6 & 0xffu) != 0u) {
            right = (int32_t)((uint32_t)offset + (uint32_t)chunk);
        } else {
            right = (int32_t)((uint32_t)A - (uint32_t)offset);
            left = (int32_t)((uint32_t)right - (uint32_t)chunk);
        }

        if (right > A) {
            right = (int32_t)((uint32_t)A - 1u);
        }
        if (left < 0) {
            left = 0;
        }

        rect.f0 = left;
        rect.f2 = right;

        uint32_t sel = (uint32_t)p7;
        if (sel <= 3) {
            uint32_t second = (uint32_t)left + p3;
            switch (sel) {
            case 0:
                CALL_THIS(*(uint32_t *)(*(uint32_t *)p2 + 0x0c), p2,
                          p1, second, p4, &rect, 0u, p10);
                break;
            case 1:
                CALL_THIS(*(uint32_t *)(*(uint32_t *)p2 + 0x08), p2,
                          p1, second, p4, &rect, 0u, p10);
                break;
            case 2:
                CALL_THIS(*(uint32_t *)(*(uint32_t *)p2 + 0x20), p2,
                          p1, second, p4, p8, &rect, 0u, p10);
                break;
            case 3:
                CALL_THIS(*(uint32_t *)(*(uint32_t *)p2 + 0x4c), p2,
                          p1, second, p4, &rect, 0u, p10);
                break;
            }
        }

        counter = (int32_t)((uint32_t)counter + 1u);
        remaining = (int32_t)((uint32_t)remaining - 1u);
        offset = (int32_t)((uint32_t)offset + (uint32_t)d);

        if (!(counter < Q)) {
            return 0;
        }
    }
}
