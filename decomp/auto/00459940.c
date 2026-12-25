#include "../decomp.h"

static int32_t *Layout_Ent_459940(uint8_t *self, int32_t idx) {
    return FIELD(int32_t *, FIELD(uint8_t *, self, 0xf0), idx * 8 + 4);
}

/* lays out the items of a wrapped/aligned row container (rows of rects, per-item alignment) */
GAME_FN(0x459940, THISCALL, void, TextLayout_ArrangeRows, (uint8_t *self)) {
    struct { uint32_t pad; uint32_t first; uint32_t last; uint32_t end; } vec1, vec2;
    int32_t rect[4];
    int32_t curW, y, rowH, idx, rowBase, maxB, align, res, delta;

    CALL(TextStyle_Assign, self + 0x7c, self + 0xc);
    rowH = 0;
    CALL(Vector_EraseTail32, self + 0x1fc, FIELD(uint32_t, self, 0x200), FIELD(uint32_t, self, 0x204));
    curW = 0;
    FIELD(uint32_t, self, 0x310) = 0;
    CALL(Vector_EraseOwned, self + 0xec, FIELD(uint32_t, self, 0xf0), FIELD(uint32_t, self, 0xf4));
    CALL(Vector_EraseTail32, self + 0x354, FIELD(uint32_t, self, 0x358), FIELD(uint32_t, self, 0x35c));

    vec2.pad = 0; vec2.first = 0; vec2.last = 0; vec2.end = 0;
    vec1.pad = 0; vec1.first = 0; vec1.last = 0; vec1.end = 0;
    y = 0;
    idx = 0;
    maxB = 0;
    rowBase = 0;

top:
    align = FIELD(int32_t, self, 0xd8);
    res = (int32_t)CALL(TextLayout_NextRun, self, (uint32_t)(uintptr_t)rect);
recheck:
    if ((curW != 0 && (rect[2] + curW + rowBase) > FIELD(int32_t, self, 0x80) &&
         (uint8_t)CALL_THIS(AT_TextLayout_IsHangingChar, self, FIELD(uint32_t, self, 0x37c)) == 0) ||
        res == 1 || res == 2) {
        delta = 0;
        if (align == 0) {
            delta = rowBase;
        } else if (align == 1) {
            delta = (FIELD(int32_t, self, 0x80) - curW) >> 1;
        } else if (align == 2) {
            delta = FIELD(int32_t, self, 0x80) - curW;
        }
        for (;;) {
            int32_t base = FIELD(int32_t, self, 0xf0);
            int32_t n;
            int32_t *obj;
            int32_t w0;
            int32_t a;
            if (base == 0) break;
            n = (FIELD(int32_t, self, 0xf4) - base) >> 3;
            if ((uint32_t)idx >= (uint32_t)n) break;
            obj = Layout_Ent_459940(self, idx);
            w0 = obj[2];
            obj[0] = obj[0] + delta;
            obj = Layout_Ent_459940(self, idx);
            obj[2] = obj[2] + delta;
            obj = Layout_Ent_459940(self, idx);
            if (obj[2] > maxB) maxB = obj[2];
            delta = FIELD(int32_t, self, 0x8c) + w0 + delta - 4;
            a = ((int32_t *)(uintptr_t)vec1.first)[idx];
            if (a == 0) {
                int32_t t = rowH - obj[3] + y;
                obj[1] = obj[1] + t;
                Layout_Ent_459940(self, idx)[3] = rowH + y;
            } else if (a == 1) {
                int32_t t = (rowH - obj[3]) / 2;
                obj[1] = obj[1] + (t + y);
                Layout_Ent_459940(self, idx)[3] = (rowH - t) + y;
            } else if (a == 2) {
                obj[1] = obj[1] + y;
                Layout_Ent_459940(self, idx)[3] += y;
            }
            obj = Layout_Ent_459940(self, idx);
            obj[2] = obj[2] - 4;
            if (((uint8_t *)(uintptr_t)vec2.first)[idx] != 0) {
                Layout_Ent_459940(self, idx)[2] += 2;
            }
            idx++;
        }
        if (FIELD(int32_t, self, 0xf0) == 0) {
            idx = 0;
        } else {
            idx = (FIELD(int32_t, self, 0xf4) - FIELD(int32_t, self, 0xf0)) >> 3;
        }
        if (rowH != 0) {
            y += FIELD(int32_t, self, 0x84) + rowH;
        } else if (res != 2) {
            y += FIELD(int32_t, self, 0x88);
        }
        curW = 0;
        rowH = 0;
        {
            int32_t m = FIELD(int32_t, self, 0x310);
            if (m != 0) {
                FIELD(uint32_t, self, 0x310) = 0;
                rowBase = (FIELD(int32_t, self, 0x8c) + rect[2] - 4) * m;
            }
        }
    }
    if (res == 1) goto top;
    if (res == 2) goto finish;

    curW = FIELD(int32_t, self, 0x8c) + rect[2] - 4 + curW;
    if (FIELD(uint8_t, self, 4) == 0) {
        if (rowH < rect[3]) rowH = rect[3];
    } else {
        if (rowH < rect[3] + 2) rowH = rect[3] + 2;
    }
    if (rowH < FIELD(int32_t, self, 0x88)) rowH = FIELD(int32_t, self, 0x88);
    {
        int32_t *nobj = (int32_t *)CALL(Mem_Alloc, 0x10);
        uint32_t flag = (nobj != 0) ? 1 : 0;
        nobj[0] = rect[0];
        nobj[1] = rect[1];
        nobj[2] = rect[2];
        nobj[3] = rect[3];
        CALL(Vector_PushOwned, self + 0xec,
                  (((uint32_t)(uintptr_t)nobj) & 0xffffff00u) | flag,
                  (uint32_t)(uintptr_t)nobj);
    }
    CALL(Vector_InsertBytes, (uint32_t)(uintptr_t)&vec2, vec2.last, 1, (uint32_t)(uintptr_t)(self + 4));
    CALL(Vector_InsertN32, (uint32_t)(uintptr_t)&vec1, vec1.last, 1, (uint32_t)(uintptr_t)(self + 0xdc));
    if (res < 0) {
        res = -res;
        goto recheck;
    }
    goto top;

finish:
    if (y != 0 && maxB != 0) {
        CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, self, 0), 0x34), self, maxB, y);
        CALL(TextStyle_Assign, self + 0x7c, self + 0xc);
        FIELD(uint32_t, self, 0x204) = FIELD(uint32_t, self, 0x200);
        FIELD(uint32_t, self, 0x3c8) = FIELD(uint32_t, self, 0xf0);
        FIELD(uint8_t, self, 0x3c4) = 1;
        CALL(Mem_Free, vec1.first);
        CALL(Mem_Free, vec2.first);
    } else {
        uint32_t endp = FIELD(uint32_t, self, 0xf4);
        uint32_t beg = FIELD(uint32_t, self, 0xf0);
        uint32_t p;
        for (p = beg; p != endp; p += 8) {
            CALL(ThreadTable_FreeSlot, p);
        }
        FIELD(uint32_t, self, 0xf4) = beg;
        CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, self, 0), 0x34), self, 1, 1);
        CALL(Mem_Free, vec1.first);
        CALL(Mem_Free, vec2.first);
    }
}
