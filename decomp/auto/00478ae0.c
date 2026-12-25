#include "../decomp.h"

typedef struct Vec16 {
    uint32_t field0;   /* 0x00 */
    uint8_t *begin;    /* 0x04 */
    uint8_t *end;      /* 0x08 */
    uint8_t *cap;      /* 0x0c */
} Vec16;
_Static_assert(offsetof(Vec16, begin) == 4 && offsetof(Vec16, end) == 8 && offsetof(Vec16, cap) == 0xc, "Vec16");

/* inserts a 16-byte element into a vector-like array at pos, growing the backing buffer if full; returns the inserted slot */
GAME_FN(0x478ae0, THISCALL, uint32_t, Vector_InsertPanelRef, (Vec16 *self, uint8_t *pos, void *val)) {
    uint8_t *end = self->end;
    uint8_t *cap = self->cap;
    uint8_t *begin = self->begin;
    int32_t index = ((int32_t)pos - (int32_t)begin) >> 4;
    int32_t freecnt = ((int32_t)cap - (int32_t)end) >> 4;

    if ((uint32_t)freecnt >= 1) {
        int32_t after = ((int32_t)end - (int32_t)pos) >> 4;
        if ((uint32_t)after >= 1) {
            CALL_THIS(AT_Vector_CopyPanelRefs, self, end - 0x10, end, end);
            end = self->end;
            CALL(Vector_AssignRefsBackward, pos, end - 0x10, end);
            CALL(SharedRef_FillRange, pos, pos + 0x10, val);
        } else {
            CALL_THIS(AT_Vector_CopyPanelRefs, self, pos, end, pos + 0x10);
            end = self->end;
            CALL_THIS(AT_Vector_FillPanelRefs, self, end, (uint32_t)(1 - (((int32_t)end - (int32_t)pos) >> 4)), val);
            end = self->end;
            CALL(SharedRef_FillRange, pos, end, val);
        }
        self->end = self->end + 0x10;
        return (uint32_t)index * 0x10 + (uint32_t)self->begin;
    }

    {
        uint32_t ecx;
        int32_t eax;
        int32_t newcap;
        uint32_t size;
        uint8_t *newbuf;
        uint8_t *dst;
        uint8_t *it;
        int32_t oldsize;

        if (begin != 0) {
            ecx = (uint32_t)(((int32_t)end - (int32_t)begin) >> 4);
            if (!(ecx > 1)) ecx = 1;
        } else {
            ecx = 1;
        }
        if (begin != 0) {
            eax = ((int32_t)end - (int32_t)begin) >> 4;
        } else {
            eax = 0;
        }
        eax = (int32_t)((uint32_t)eax + ecx);
        newcap = eax;
        if (eax < 0) eax = 0;
        size = (uint32_t)eax << 4;

        newbuf = (uint8_t *)CALL(Mem_Alloc, size);
        dst = newbuf;
        it = self->begin;
        while (it != pos) {
            CALL(SharedRef_CopyPanel, dst, it);
            it += 0x10;
            dst += 0x10;
        }
        CALL(SharedRef_CopyPanel, dst, val);
        dst += 0x10;
        CALL_THIS(AT_Vector_CopyPanelRefs, self, pos, self->end, dst);
        CALL_THIS(AT_Vector_DestroyRefs, self, self->begin, self->end);
        CALL(Mem_Free, self->begin);
        self->cap = newbuf + ((uint32_t)newcap << 4);
        oldsize = (int32_t)CALL(Vector_CountRefs, self);
        self->begin = newbuf;
        self->end = newbuf + ((uint32_t)(oldsize + 1) << 4);
        return (uint32_t)index * 0x10 + (uint32_t)newbuf;
    }
}
