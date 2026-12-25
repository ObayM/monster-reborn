#include "../decomp.h"

/* assigns a by-value vector (16-byte object: allocator, begin, end, cap) plus two fields,
   then destroys/frees the temporary vector */
typedef struct VecState VecState;
struct VecState {
    uint32_t alloc;  /* 0x00 */
    char    *begin;  /* 0x04 */
    char    *end;    /* 0x08 */
    char    *cap;    /* 0x0c */
    uint32_t f10;    /* 0x10 */
    uint32_t f14;    /* 0x14 */
};
_Static_assert(offsetof(VecState, alloc) == 0x00 && offsetof(VecState, begin) == 0x04 &&
               offsetof(VecState, end) == 0x08 && offsetof(VecState, cap) == 0x0c &&
               offsetof(VecState, f10) == 0x10 && offsetof(VecState, f14) == 0x14, "VecState");

GAME_FN(0x462d80, THISCALL, uint32_t, UndoStep_Set,
        (VecState *self, uint32_t alloc, char *first, char *last, uint32_t cap,
         uint32_t f10, uint32_t f14))
{
    /* the six arguments are the source object, and callees may write to it */
    VecState *src = (VecState *)STACK_ARGS(uint32_t, 0);

    if (self != src) {
        char *from = src->begin;
        char *to = src->end;
        uint32_t srcCnt = from ? (uint32_t)((int32_t)((uint32_t)to - (uint32_t)from) >> 3) : 0;
        uint32_t dstCnt = self->begin ? (uint32_t)((int32_t)((uint32_t)self->end - (uint32_t)self->begin) >> 3) : 0;

        if (srcCnt > dstCnt) {
            uint32_t capacity = CALL(Vector8_GetCapacity, self);
            if (CALL(Vector8_GetCount, src) > capacity) {
                CALL_THIS(AT_Vector_FreeOwnedRange, self, self->begin, self->end);
                CALL(Mem_Free, self->begin);
                int32_t n = (int32_t)CALL(Vector8_GetCount, src);
                if (n < 0)
                    n = 0;
                char *nb = (char *)CALL(Mem_Alloc, (uint32_t)n << 3);
                char *l = src->end;
                self->begin = nb;
                char *ne = (char *)CALL_THIS(AT_Vector8_MoveConstructRange, self, src->begin, l, nb);
                self->end = ne;
                self->cap = ne;
            } else {
                char *start = src->begin;
                uint32_t dsize = CALL(Vector8_GetCount, self);
                char *mid = start + (dsize << 3);
                CALL(Vector8_MoveArrays, src->begin, mid, self->begin);
                char *oldEnd = self->end;
                CALL_THIS(AT_Vector8_MoveConstructRange, self, mid, src->end, oldEnd);
                uint32_t n = CALL(Vector8_GetCount, src);
                self->end = (char *)((uint32_t)self->begin + (n << 3));
            }
        } else {
            char *newEnd = (char *)CALL(Vector8_MoveArrays, from, to, self->begin);
            CALL_THIS(AT_Vector_FreeOwnedRange, self, newEnd, self->end);
            uint32_t n = CALL(Vector8_GetCount, src);
            self->end = (char *)((uint32_t)self->begin + (n << 3));
        }
    }

    uint32_t a = src->f10, b = src->f14;
    char *end = src->end;
    self->f10 = a;
    self->f14 = b;

    for (char *it = src->begin; it != end; it += 8) {
        if (*(uint8_t *)it != 0) {
            CALL(Mem_Free, *(uint32_t *)(it + 4));
        }
    }
    return CALL(Mem_Free, src->begin);
}
