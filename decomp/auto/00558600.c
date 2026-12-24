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
        if (sel <= 3u) {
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

    uint8_t *fr = (uint8_t *)guest_frame();
    int32_t *argslot = (int32_t *)(fr + 0x30);
    int32_t *Lslot = (int32_t *)(fr + 0x10);
    TileRect_558600 *rect = (TileRect_558600 *)(fr + 0x1c);
    int32_t *counter = (int32_t *)(fr + 0x08);
    int32_t *remaining = (int32_t *)(fr + 0x0c);
    int32_t *stepslot = (int32_t *)(fr + 0x14);
    int32_t *Qslot = (int32_t *)(fr + 0x18);

    argslot[0] = (int32_t)p1;
    argslot[1] = (int32_t)p2;
    argslot[2] = (int32_t)p3;
    argslot[3] = (int32_t)p4;
    argslot[4] = (int32_t)p5;
    argslot[5] = (int32_t)p6;
    argslot[6] = (int32_t)p7;
    argslot[7] = (int32_t)p8;
    argslot[8] = (int32_t)p9;
    argslot[9] = (int32_t)p10;
    Lslot[0] = 0;

    uint32_t edi = p1;
    uint32_t vt = *(uint32_t *)p1;
    CALL_THIS(*(uint32_t *)(vt + 0x38), p1, argslot, Lslot);

    int32_t A = argslot[0];
    int32_t d = argslot[8];
    int32_t Lval = Lslot[0];

    rect->f1 = 0;
    counter[0] = 0;

    int32_t num = (int32_t)((uint32_t)A + (uint32_t)d + 1u);
    int32_t Q = num / d;
    Qslot[0] = Q;

    uint32_t prod = ((uint32_t)Q + (uint32_t)d) * (uint32_t)p5;
    int32_t stepv = Sar8_558600(prod + ((prod & 0x80000000u) ? 0xffu : 0u));
    stepslot[0] = stepv;
    rect->f3 = Lval;

    if (Q <= 0) {
        return 0;
    }

    uint32_t p4b = (uint32_t)argslot[3];
    uint32_t p2b = (uint32_t)argslot[1];
    uint32_t p10b = (uint32_t)argslot[9];
    argslot[4] = 0;
    remaining[0] = stepv;

    for (;;) {
        if (counter[0] >= stepv) {
            return 0;
        }

        int32_t chunk = remaining[0];
        if (chunk > d) {
            chunk = d;
        }

        uint8_t cond = (uint8_t)((uint32_t)argslot[5] & 0xffu);
        int32_t offset = argslot[4];
        rect->f0 = offset;

        int32_t left;
        int32_t right;
        if (cond != 0) {
            right = (int32_t)((uint32_t)offset + (uint32_t)chunk);
            rect->f2 = right;
            left = offset;
        } else {
            right = (int32_t)((uint32_t)A - (uint32_t)offset);
            rect->f2 = right;
            left = (int32_t)((uint32_t)right - (uint32_t)chunk);
            rect->f0 = left;
        }

        if (right > A) {
            right = (int32_t)((uint32_t)A - 1u);
            rect->f2 = right;
        }
        if (left < 0) {
            left = 0;
            rect->f0 = left;
        }

        uint32_t sel = (uint32_t)argslot[6];
        if (sel <= 3u) {
            uint32_t second = (uint32_t)left + (uint32_t)argslot[2];
            uint32_t vt2 = *(uint32_t *)p2b;
            switch (sel) {
            case 0:
                CALL_THIS(*(uint32_t *)(vt2 + 0x0c), p2b,
                          edi, second, p4b, rect, 0u, p10b);
                break;
            case 1:
                CALL_THIS(*(uint32_t *)(vt2 + 0x08), p2b,
                          edi, second, p4b, rect, 0u, p10b);
                break;
            case 2:
                CALL_THIS(*(uint32_t *)(vt2 + 0x20), p2b,
                          edi, second, p4b, (uint32_t)argslot[7], rect,
                          0u, p10b);
                break;
            case 3:
                CALL_THIS(*(uint32_t *)(vt2 + 0x4c), p2b,
                          edi, second, p4b, rect, 0u, p10b);
                break;
            }
        }

        counter[0] = (int32_t)((uint32_t)counter[0] + 1u);
        remaining[0] = (int32_t)((uint32_t)remaining[0] - 1u);
        argslot[4] = (int32_t)((uint32_t)argslot[4] + (uint32_t)d);

        if (!(counter[0] < Q)) {
            return 0;
        }
    }
}
