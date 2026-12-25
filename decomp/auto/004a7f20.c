#include "../decomp.h"

/* vector insert: inserts n copies of val before pos, preserving SharedRef link sharing */
typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t *vtbl;    /* 0x00 */
    uint32_t obj;      /* 0x04 */
    SharedRef *next;   /* 0x08 */
    SharedRef *prev;   /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtbl) == 0 && offsetof(SharedRef, obj) == 4 &&
               offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc,
               "SharedRef");

typedef struct RefVec RefVec;
struct RefVec {
    uint32_t unknown;  /* 0x00 */
    SharedRef *begin;  /* 0x04 */
    SharedRef *end;    /* 0x08 */
    SharedRef *cap;    /* 0x0c */
};
_Static_assert(offsetof(RefVec, begin) == 4 && offsetof(RefVec, end) == 8 &&
               offsetof(RefVec, cap) == 0xc,
               "RefVec");

static int32_t ArithShift4(uint32_t x) {
    if (x & 0x80000000u) {
        return (int32_t)((x >> 4) | 0xf0000000u);
    }
    return (int32_t)(x >> 4);
}

GAME_FN(0x4a7f20, THISCALL, void, Vector_InsertSharedRefs,
        (RefVec *self, SharedRef *pos, uint32_t n, SharedRef *val))
{
    SharedRef *initial_end = self->end;
    int32_t free_cnt = ArithShift4((uint32_t)self->cap - (uint32_t)initial_end);

    if ((uint32_t)free_cnt >= n) {
        int32_t after_pos = ArithShift4((uint32_t)initial_end - (uint32_t)pos);

        if ((uint32_t)after_pos >= n) {
            if (n != 0) {
                uint32_t nbytes = n << 4;
                SharedRef *old_end = self->end;

                SharedRef *src = (SharedRef *)((uint32_t)old_end - nbytes);
                SharedRef *dst = old_end;
                if (src != old_end) {
                    do {
                        CALL(SharedRef_ConstructCopy, dst, src);
                        src = (SharedRef *)((uint32_t)src + 16);
                        dst = (SharedRef *)((uint32_t)dst + 16);
                    } while (src != old_end);
                }

                SharedRef *cur_end = self->end;
                SharedRef *src2 = (SharedRef *)((uint32_t)cur_end - nbytes);
                SharedRef *dst2 = cur_end;
                if (pos != src2) {
                    do {
                        src2 = (SharedRef *)((uint32_t)src2 - 16);
                        dst2 = (SharedRef *)((uint32_t)dst2 - 16);
                        if (dst2 != src2) {
                            CALL_THIS(dst2->vtbl[1], dst2);
                            if (src2->next != 0) {
                                dst2->next = src2;
                                dst2->prev = src2->prev;
                                src2->prev->next = dst2;
                                src2->prev = dst2;
                            }
                            dst2->obj = src2->obj;
                        }
                    } while (src2 != pos);
                }

                SharedRef *fill = pos;
                SharedRef *fill_end = (SharedRef *)((uint32_t)pos + nbytes);
                if (pos != fill_end) {
                    do {
                        if (fill != val) {
                            CALL_THIS(fill->vtbl[1], fill);
                            if (val->next != 0) {
                                fill->next = val;
                                fill->prev = val->prev;
                                val->prev->next = fill;
                                val->prev = fill;
                            }
                            fill->obj = val->obj;
                        }
                        fill = (SharedRef *)((uint32_t)fill + 16);
                    } while (fill != fill_end);
                }

                self->end = (SharedRef *)((uint32_t)self->end + nbytes);
            }
            return;
        }

        {
            uint32_t nbytes = n << 4;
            SharedRef *old_end = self->end;
            SharedRef *src = pos;
            SharedRef *dst = (SharedRef *)((uint32_t)pos + nbytes);

            if (pos != old_end) {
                do {
                    CALL(SharedRef_ConstructCopy, dst, src);
                    src = (SharedRef *)((uint32_t)src + 16);
                    dst = (SharedRef *)((uint32_t)dst + 16);
                } while (src != old_end);
            }

            SharedRef *end2 = self->end;
            int32_t tail_cnt = ArithShift4((uint32_t)end2 - (uint32_t)pos);
            uint32_t remaining = n - (uint32_t)tail_cnt;
            SharedRef *fill = end2;

            if (remaining != 0) {
                do {
                    CALL(SharedRef_ConstructCopy, fill, val);
                    fill = (SharedRef *)((uint32_t)fill + 16);
                    remaining--;
                } while (remaining != 0);
            }

            SharedRef *end3 = self->end;
            SharedRef *p = pos;
            if (p != end3) {
                do {
                    CALL(SharedRef_Assign, p, val);
                    p = (SharedRef *)((uint32_t)p + 16);
                } while (p != end3);
            }

            self->end = (SharedRef *)((uint32_t)end3 + nbytes);
            return;
        }
    }

    {
        SharedRef *orig_begin = self->begin;
        uint32_t maxcnt;

        if (orig_begin != 0) {
            int32_t sz = ArithShift4((uint32_t)initial_end - (uint32_t)orig_begin);
            if (n < (uint32_t)sz) {
                maxcnt = (uint32_t)sz;
            } else {
                maxcnt = n;
            }
        } else {
            maxcnt = n;
        }

        uint32_t extra = 0;
        if (orig_begin != 0) {
            extra = (uint32_t)ArithShift4((uint32_t)initial_end - (uint32_t)orig_begin);
        }

        uint32_t alloc_count = maxcnt + extra;
        if (alloc_count & 0x80000000u) {
            alloc_count = 0;
        }

        SharedRef *newbuf =
            (SharedRef *)CALL(Mem_Alloc, alloc_count << 4);

        SharedRef *dst = newbuf;
        SharedRef *copy_src = orig_begin;
        while (copy_src != pos) {
            CALL(SharedRef_ConstructCopy, dst, copy_src);
            copy_src = (SharedRef *)((uint32_t)copy_src + 16);
            dst = (SharedRef *)((uint32_t)dst + 16);
        }

        SharedRef *fill_dst = dst;
        if (n != 0) {
            uint32_t cnt = n;
            do {
                CALL(SharedRef_ConstructCopy, fill_dst, val);
                fill_dst = (SharedRef *)((uint32_t)fill_dst + 16);
                cnt--;
            } while (cnt != 0);
        }

        SharedRef *suffix_dst =
            (SharedRef *)((uint32_t)dst + (n << 4));
        SharedRef *suffix_src = pos;
        SharedRef *old_end = self->end;
        if (suffix_src != old_end) {
            SharedRef *sdst = suffix_dst;
            do {
                CALL(SharedRef_ConstructCopy, sdst, suffix_src);
                suffix_src = (SharedRef *)((uint32_t)suffix_src + 16);
                sdst = (SharedRef *)((uint32_t)sdst + 16);
            } while (suffix_src != old_end);
        }

        SharedRef *d = self->begin;
        SharedRef *dend = self->end;
        while (d != dend) {
            CALL_THIS(d->vtbl[0], d, 0);
            d = (SharedRef *)((uint32_t)d + 16);
        }

        CALL(Mem_Free, orig_begin);

        self->cap = (SharedRef *)((uint32_t)newbuf + (alloc_count << 4));

        if (orig_begin != 0) {
            uint32_t old_size =
                (uint32_t)ArithShift4((uint32_t)self->end - (uint32_t)orig_begin);
            self->begin = newbuf;
            self->end =
                (SharedRef *)((uint32_t)newbuf + ((old_size + n) << 4));
        } else {
            self->begin = newbuf;
            self->end = (SharedRef *)((uint32_t)newbuf + (n << 4));
        }
    }
}
