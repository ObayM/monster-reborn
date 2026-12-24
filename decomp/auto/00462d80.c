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

GAME_FN(0x462d80, THISCALL, void, VecState_Assign_462d80,
        (VecState *self, uint32_t alloc, char *first, char *last, uint32_t cap,
         uint32_t f10, uint32_t f14))
{
    VecState tmp;
    tmp.alloc = alloc;
    tmp.begin = first;
    tmp.end = last;
    tmp.cap = (char *)cap;

    if ((uint32_t)self != (uint32_t)&tmp) {
        uint32_t srcCnt;
        if (first == (char *)0)
            srcCnt = 0;
        else
            srcCnt = (uint32_t)((int32_t)((uint32_t)last - (uint32_t)first) >> 3);

        uint32_t dstCnt;
        if (self->begin == (char *)0)
            dstCnt = 0;
        else
            dstCnt = (uint32_t)((int32_t)((uint32_t)self->end - (uint32_t)self->begin) >> 3);

        if (srcCnt > dstCnt) {
            uint32_t capacity = CALL_THIS(0x477f40, self);
            uint32_t count = CALL_THIS(0x477940, &tmp);
            if (count > capacity) {
                CALL_STD(0x45bbd0, self->begin, self->end);
                CALL_CDECL(0x54a2d0, self->begin);
                uint32_t n = CALL_THIS(0x477940, &tmp);
                if ((int32_t)n < 0)
                    n = 0;
                char *nb = (char *)CALL_CDECL(0x54a1d0, n << 3);
                self->begin = nb;
                char *ne = (char *)CALL_STD(0x477f60, first, last, nb);
                self->end = ne;
                self->cap = ne;
            } else {
                uint32_t dsize = CALL_THIS(0x477940, self);
                char *mid = (char *)((uint32_t)first + (dsize << 3));
                CALL_CDECL(0x479370, first, mid, self->begin);
                char *oldEnd = self->end;
                CALL_STD(0x477f60, mid, last, oldEnd);
                uint32_t n = CALL_THIS(0x477940, &tmp);
                self->end = (char *)((uint32_t)self->begin + (n << 3));
            }
        } else {
            char *newEnd = (char *)CALL_CDECL(0x479370, first, last, self->begin);
            CALL_STD(0x45bbd0, newEnd, self->end);
            uint32_t n = CALL_THIS(0x477940, &tmp);
            self->end = (char *)((uint32_t)self->begin + (n << 3));
        }
    }

    self->f10 = f10;
    self->f14 = f14;

    {
        char *it = first;
        if (it != last) {
            do {
                if (*(uint8_t *)it != 0) {
                    CALL_CDECL(0x54a2d0, *(uint32_t *)(it + 4));
                }
                it += 8;
            } while (it != last);
        }
    }
    CALL_CDECL(0x54a2d0, first);
}
