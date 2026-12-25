#include "../decomp.h"

typedef struct {
    uint32_t vtbl;   /* 0x00 */
    uint32_t ptr;    /* 0x04 */
    uint8_t owns;    /* 0x08 */
    uint8_t pad[3];
} Buf_466290;
_Static_assert(sizeof(Buf_466290) == 12 && offsetof(Buf_466290, ptr) == 4 && offsetof(Buf_466290, owns) == 8, "Buf_466290");

#define P466290(x) ((uint8_t *)(uintptr_t)(x))

/* lays out the items of one group on a grid and sets their start/target positions */
GAME_FN(0x466290, THISCALL, void, DeckTable_ArrangeRow, (uint32_t self, int32_t idx, uint32_t p3, uint32_t p4)) {
    uint8_t *base = P466290(self);
    uint8_t *v48 = base + (idx + 2) * 16;
    int32_t vb = FIELD(int32_t, v48, 4);
    int32_t ve = FIELD(int32_t, v48, 8);
    if (vb == 0 || (((uint32_t)(ve - vb)) & 0xfffffff0u) == 0)
        return;

    uint8_t *v44 = base + idx * 16;
    int32_t local_50 = 0, local_54 = 0;
    uint32_t it = FIELD(uint32_t, v44, 0x24);
    it = FIELD(uint32_t, P466290(it), 4);
    uint32_t arg;
    if (FIELD(int32_t, P466290(it), 0x74) < 0x80)
        arg = 0;
    else
        arg = FIELD(uint32_t, P466290(it), 0x14);
    uint32_t obj = CALL(ImageList_Get, (uint32_t)CardArt_MiniList, arg);
    uint32_t fn = FIELD(uint32_t, P466290(FIELD(uint32_t, P466290(obj), 0)), 0x38);
    CALL_THIS(fn, obj, (uint32_t)(uintptr_t)&local_50, (uint32_t)(uintptr_t)&local_54);

    int32_t x1 = 0, y1 = 0, x2 = 0, y2 = 0, dv = 0, thresh = 0;
    uint32_t rows = 0;
    switch (idx) {
    case 0:
        y1 = GAME_VAR(int32_t, 0x5db664);
        x1 = GAME_VAR(int32_t, ADDR(DeckTable_RowRects));
        x2 = GAME_VAR(int32_t, 0x5db668);
        y2 = GAME_VAR(int32_t, 0x5db66c);
        rows = 4; dv = 10; thresh = 0x28;
        break;
    case 1:
        x1 = GAME_VAR(int32_t, 0x5db670);
        y1 = GAME_VAR(int32_t, 0x5db674);
        x2 = GAME_VAR(int32_t, 0x5db678);
        y2 = GAME_VAR(int32_t, 0x5db67c);
        rows = 1; dv = 10; thresh = 10;
        break;
    case 2:
        x1 = GAME_VAR(int32_t, 0x5db680);
        y1 = GAME_VAR(int32_t, 0x5db684);
        x2 = GAME_VAR(int32_t, 0x5db688);
        y2 = GAME_VAR(int32_t, 0x5db68c);
        rows = 1; dv = 10; thresh = 10;
        break;
    case 3: {
        uint32_t b = FIELD(uint32_t, v44, 0x24);
        uint32_t e = FIELD(uint32_t, v44, 0x28);
        if (b == e)
            return;
        do {
            uint32_t q = FIELD(uint32_t, P466290(b), 4);
            b += 0x10;
            FIELD(uint8_t, P466290(q), 4) = 1;
        } while (b != FIELD(uint32_t, base, 0x58));
        return;
    }
    default:
        dv = (int32_t)p3;
        break;
    }

    uint8_t *pp = base + (idx + 0x1c) * 16;
    int32_t p0 = FIELD(int32_t, pp, 0);
    int32_t p1 = FIELD(int32_t, pp, 4);
    int32_t p2 = FIELD(int32_t, pp, 8);
    int32_t p3v = FIELD(int32_t, pp, 12);
    int32_t base_x = x1 + p0;
    int32_t base_y = y1 + p1;
    int32_t tw = (x2 + p2) - base_x;
    int32_t H = ((y2 + p3v) - base_y) - local_54;
    int32_t span = tw - local_50;
    int32_t dividend = local_50 / 2 + span;
    int32_t step = dividend / dv;

    int32_t cnt;
    if (FIELD(int32_t, v48, 4) == 0)
        cnt = 0;
    else
        cnt = (FIELD(int32_t, v48, 8) - FIELD(int32_t, v48, 4)) >> 4;
    if (cnt > thresh) {
        int32_t c2;
        if (FIELD(int32_t, v48, 4) == 0)
            c2 = 0;
        else
            c2 = (FIELD(int32_t, v48, 8) - FIELD(int32_t, v48, 4)) >> 4;
        uint32_t q = (uint32_t)(c2 - 1) / rows;
        step = (int32_t)((uint32_t)span / q);
    }

    if (rows == 1) {
        rows = 0;
    } else {
        int32_t c = (int32_t)(rows - 1);
        rows = (uint32_t)((c / 2 + H) / c);
    }

    int32_t k = 1;
    if (idx == 0)
        FIELD(int32_t, base, 0x1b4) = span / step + 1;

    Buf_466290 buf34;
    buf34.vtbl = ADDR(AutoArray_BaseVtable);
    buf34.ptr = 0;
    buf34.owns = 0;

    if ((uint8_t)p4 != 0 && idx != 3 && (uint8_t)p3 == 0) {
        int32_t n = 0;
        if (FIELD(int32_t, v48, 4) != 0)
            n = (FIELD(int32_t, v48, 8) - FIELD(int32_t, v48, 4)) >> 4;
        uint32_t mem = CALL(Mem_Alloc, (uint32_t)(n * 8));
        Buf_466290 buf28;
        buf28.vtbl = ADDR(AutoArray_BaseVtable);
        buf28.ptr = mem;
        buf28.owns = 1;
        CALL(OwnedArray_MoveFrom, (uint32_t)(uintptr_t)&buf34, (uint32_t)(uintptr_t)&buf28);
        buf28.vtbl = ADDR(AutoArray_BaseVtable);
        CALL(AutoArray_Free, (uint32_t)(uintptr_t)&buf28);

        int32_t sx = 0, sy = 0;
        for (int32_t i = 0; i < n; i++) {
            uint8_t *bp = P466290(buf34.ptr);
            FIELD(int32_t, bp, i * 8) = local_50 / 2 + sx + base_x;
            FIELD(int32_t, bp, i * 8 + 4) = local_54 / 2 + sy + base_y;
            sx += step;
            if (sx > span) {
                sx = 0;
                sy += (int32_t)rows;
            }
        }

        int32_t iv4 = 0, g = -1, ni = 0, off = 0, rem = n;
        while (rem > 0) {
            uint32_t lst = FIELD(uint32_t, v44, 0x24);
            uint32_t el = FIELD(uint32_t, P466290(lst), off + 4);
            if (g == FIELD(int32_t, P466290(el), 0x50)) {
                ni++;
            } else {
                uint32_t arr = FIELD(uint32_t, v44, 0xb4);
                iv4 += 0x10;
                uint32_t q = FIELD(uint32_t, P466290(arr), iv4 - 0xc);
                ni = FIELD(int32_t, P466290(q), 8);
                g = FIELD(int32_t, P466290(q), 0);
            }
            if (FIELD(uint8_t, P466290(el), 4) != 0) {
                uint8_t *bp = P466290(buf34.ptr);
                int32_t ty = FIELD(int32_t, bp, ni * 8 + 4);
                int32_t tx = FIELD(int32_t, bp, ni * 8);
                uint8_t *e = P466290(el);
                FIELD(int32_t, e, 0x20) = 0;
                FIELD(uint8_t, e, 0x84) = 1;
                FIELD(int32_t, e, 0x5c) = tx;
                FIELD(int32_t, e, 0x54) = tx;
                FIELD(int32_t, e, 0x64) = tx;
                FIELD(int32_t, e, 0x60) = ty;
                FIELD(int32_t, e, 0x58) = ty;
                FIELD(int32_t, e, 0x68) = ty;
                FIELD(int32_t, e, 0x80) = 0x100;
            }
            off += 0x10;
            rem--;
        }
    }

    {
        int32_t x = 0, y = 0, j = 0, off = 0;
        for (;;) {
            int32_t c3;
            if (FIELD(int32_t, v48, 4) == 0)
                c3 = 0;
            else
                c3 = (FIELD(int32_t, v48, 8) - FIELD(int32_t, v48, 4)) >> 4;
            if (j >= c3)
                break;
            uint32_t lst = FIELD(uint32_t, v44, 0x24);
            uint8_t *e = P466290(FIELD(uint32_t, P466290(lst), off + 4));
            if (FIELD(uint8_t, e, 4) != 0) {
                if ((uint8_t)p3 == 0) {
                    int32_t ty = local_54 / 2 + y + base_y;
                    int32_t tx = local_50 / 2 + x + base_x;
                    FIELD(uint8_t, e, 0x84) = 1;
                    FIELD(int32_t, e, 0x68) = ty;
                    FIELD(int32_t, e, 0x64) = tx;
                    FIELD(int32_t, e, 0x5c) = FIELD(int32_t, e, 0x54);
                    FIELD(int32_t, e, 0x20) = 0;
                    FIELD(int32_t, e, 0x60) = FIELD(int32_t, e, 0x58);
                    FIELD(int32_t, e, 0x80) = 0;
                } else {
                    int32_t ty = local_54 / 2 + y + base_y;
                    int32_t tx = local_50 / 2 + x + base_x;
                    FIELD(int32_t, e, 0x20) = 0;
                    FIELD(uint8_t, e, 0x84) = 1;
                    FIELD(int32_t, e, 0x60) = ty;
                    FIELD(int32_t, e, 0x5c) = tx;
                    FIELD(int32_t, e, 0x54) = tx;
                    FIELD(int32_t, e, 0x64) = tx;
                    FIELD(int32_t, e, 0x58) = ty;
                    FIELD(int32_t, e, 0x68) = ty;
                    FIELD(int32_t, e, 0x80) = 0x100;
                }
                x += step;
                int32_t kk = k;
                k++;
                uint32_t lst2 = FIELD(uint32_t, v44, 0x24);
                uint8_t *e2 = P466290(FIELD(uint32_t, P466290(lst2), off + 4));
                FIELD(int32_t, e2, 0xc) = kk;
                if (x > span) {
                    x = 0;
                    y += (int32_t)rows;
                }
            }
            j++;
            off += 0x10;
        }
    }

    buf34.vtbl = ADDR(AutoArray_BaseVtable);
    if (buf34.ptr != 0 && buf34.owns != 0)
        CALL(Mem_Free, buf34.ptr);
}
