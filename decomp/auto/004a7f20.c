#include "../types/std.h"

/* std::vector<SharedRef>::insert: puts count copies of val before pos, moving nodes together with their ring links */

/* arithmetic shift right by 4: the number of 16-byte nodes between two pointers */
static int32_t ArithShift4(uint32_t x) {
    if (x & 0x80000000u) {
        return (int32_t)((x >> 4) | 0xf0000000u);
    }
    return (int32_t)(x >> 4);
}

GAME_FN(0x4a7f20, THISCALL, void, Vector_InsertSharedRefs,
        (Vector *self, SharedRef *pos, uint32_t count, SharedRef *val))
{
    SharedRef *last = (SharedRef *)self->last;
    int32_t free_slots = ArithShift4((uint32_t)self->end - (uint32_t)last);

    if ((uint32_t)free_slots >= count) {
        int32_t slots_after = ArithShift4((uint32_t)last - (uint32_t)pos);

        if ((uint32_t)slots_after >= count) {
            if (count != 0) {
                uint32_t bytes = count << 4;
                SharedRef *old_last = (SharedRef *)self->last;

                /* move the last count nodes out of the way, to the end */
                SharedRef *src = (SharedRef *)((uint32_t)old_last - bytes);
                SharedRef *dst = old_last;
                if (src != old_last) {
                    do {
                        CALL(SharedRef_ConstructCopy, dst, src);
                        src = (SharedRef *)((uint32_t)src + 16);
                        dst = (SharedRef *)((uint32_t)dst + 16);
                    } while (src != old_last);
                }

                /* shift everything from pos up, linking the moved nodes into val's ring */
                SharedRef *end = (SharedRef *)self->last;
                src = (SharedRef *)((uint32_t)end - bytes);
                dst = end;
                if (pos != src) {
                    do {
                        src = (SharedRef *)((uint32_t)src - 16);
                        dst = (SharedRef *)((uint32_t)dst - 16);
                        if (dst != src) {
                            VCALL(dst, 4);
                            if (src->next != 0) {
                                dst->next = src;
                                dst->prev = src->prev;
                                src->prev->next = dst;
                                src->prev = dst;
                            }
                            dst->obj = src->obj;
                        }
                    } while (src != pos);
                }

                /* fill the gap at pos with copies of val */
                dst = pos;
                SharedRef *dst_end = (SharedRef *)((uint32_t)pos + bytes);
                if (pos != dst_end) {
                    do {
                        if (dst != val) {
                            VCALL(dst, 4);
                            if (val->next != 0) {
                                dst->next = val;
                                dst->prev = val->prev;
                                val->prev->next = dst;
                                val->prev = dst;
                            }
                            dst->obj = val->obj;
                        }
                        dst = (SharedRef *)((uint32_t)dst + 16);
                    } while (dst != dst_end);
                }

                self->last = (uint8_t *)((uint32_t)self->last + bytes);
            }
            return;
        }

        {
            /* only part of the new run fits before the end: shift the tail up and fill the rest */
            uint32_t bytes = count << 4;
            SharedRef *old_last = (SharedRef *)self->last;
            SharedRef *src = pos;
            SharedRef *dst = (SharedRef *)((uint32_t)pos + bytes);

            if (pos != old_last) {
                do {
                    CALL(SharedRef_ConstructCopy, dst, src);
                    src = (SharedRef *)((uint32_t)src + 16);
                    dst = (SharedRef *)((uint32_t)dst + 16);
                } while (src != old_last);
            }

            SharedRef *end = (SharedRef *)self->last;
            int32_t tail_slots = ArithShift4((uint32_t)end - (uint32_t)pos);
            uint32_t left = count - (uint32_t)tail_slots;
            SharedRef *fill = end;

            if (left != 0) {
                do {
                    CALL(SharedRef_ConstructCopy, fill, val);
                    fill = (SharedRef *)((uint32_t)fill + 16);
                    left--;
                } while (left != 0);
            }

            end = (SharedRef *)self->last;
            SharedRef *node = pos;
            if (node != end) {
                do {
                    CALL(SharedRef_Assign, node, val);
                    node = (SharedRef *)((uint32_t)node + 16);
                } while (node != end);
            }

            self->last = (uint8_t *)((uint32_t)end + bytes);
            return;
        }
    }

    {
        /* not enough room: allocate a fresh buffer and rebuild the vector around the insert */
        SharedRef *first = (SharedRef *)self->first;
        uint32_t max_count;

        if (first != 0) {
            int32_t size = ArithShift4((uint32_t)last - (uint32_t)first);
            if (count < (uint32_t)size) {
                max_count = (uint32_t)size;
            } else {
                max_count = count;
            }
        } else {
            max_count = count;
        }

        uint32_t extra = 0;
        if (first != 0) {
            extra = (uint32_t)ArithShift4((uint32_t)last - (uint32_t)first);
        }

        uint32_t alloc_count = max_count + extra;
        if (alloc_count & 0x80000000u) {
            alloc_count = 0;
        }

        SharedRef *new_first = (SharedRef *)CALL(Mem_Alloc, alloc_count << 4);

        SharedRef *dst = new_first;
        SharedRef *src = first;
        while (src != pos) {
            CALL(SharedRef_ConstructCopy, dst, src);
            src = (SharedRef *)((uint32_t)src + 16);
            dst = (SharedRef *)((uint32_t)dst + 16);
        }

        SharedRef *fill = dst;
        if (count != 0) {
            uint32_t left = count;
            do {
                CALL(SharedRef_ConstructCopy, fill, val);
                fill = (SharedRef *)((uint32_t)fill + 16);
                left--;
            } while (left != 0);
        }

        SharedRef *suffix_dst = (SharedRef *)((uint32_t)dst + (count << 4));
        SharedRef *suffix_src = pos;
        SharedRef *old_last = (SharedRef *)self->last;
        if (suffix_src != old_last) {
            SharedRef *sdst = suffix_dst;
            do {
                CALL(SharedRef_ConstructCopy, sdst, suffix_src);
                suffix_src = (SharedRef *)((uint32_t)suffix_src + 16);
                sdst = (SharedRef *)((uint32_t)sdst + 16);
            } while (suffix_src != old_last);
        }

        SharedRef *node = (SharedRef *)self->first;
        SharedRef *old_end = (SharedRef *)self->last;
        while (node != old_end) {
            VCALL(node, 0, 0);
            node = (SharedRef *)((uint32_t)node + 16);
        }

        CALL(Mem_Free, first);

        self->end = (uint8_t *)((uint32_t)new_first + (alloc_count << 4));

        if (first != 0) {
            uint32_t old_size =
                (uint32_t)ArithShift4((uint32_t)self->last - (uint32_t)first);
            self->first = (uint8_t *)new_first;
            self->last = (uint8_t *)((uint32_t)new_first + ((old_size + count) << 4));
        } else {
            self->first = (uint8_t *)new_first;
            self->last = (uint8_t *)((uint32_t)new_first + (count << 4));
        }
    }
}
