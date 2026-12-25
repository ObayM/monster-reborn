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
    uint32_t free_slots = (uint32_t)ArithShift4((uint32_t)self->end - (uint32_t)last);

    if (free_slots >= count) {
        uint32_t slots_after = (uint32_t)ArithShift4((uint32_t)last - (uint32_t)pos);

        if (slots_after >= count) {
            if (count != 0) {
                uint32_t bytes = count << 4;
                SharedRef *old_last = (SharedRef *)self->last;

                /* move the last count nodes out of the way, to the end */
                SharedRef *src = old_last - count;
                SharedRef *dst = old_last;
                if (src != old_last) {
                    do {
                        CALL(SharedRef_ConstructCopy, dst, src);
                        src++;
                        dst++;
                    } while (src != old_last);
                }

                /* shift everything from pos up, linking the moved nodes into val's ring */
                SharedRef *end = (SharedRef *)self->last;
                src = end - count;
                dst = end;
                if (pos != src) {
                    do {
                        src--;
                        dst--;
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
                SharedRef *dst_end = pos + count;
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
                        dst++;
                    } while (dst != dst_end);
                }

                self->last = (uint8_t *)((SharedRef *)self->last + count);
            }
            return;
        }

        /* only part of the new run fits before the end: shift the tail up and fill the rest */
        {
            uint32_t bytes = count << 4;
            SharedRef *old_last = (SharedRef *)self->last;
            SharedRef *src = pos;
            SharedRef *dst = pos + count;

            if (pos != old_last) {
                do {
                    CALL(SharedRef_ConstructCopy, dst, src);
                    src++;
                    dst++;
                } while (src != old_last);
            }

            SharedRef *end = (SharedRef *)self->last;
            uint32_t tail_slots = (uint32_t)ArithShift4((uint32_t)end - (uint32_t)pos);
            uint32_t left = count - tail_slots;
            SharedRef *fill = end;

            if (left != 0) {
                do {
                    CALL(SharedRef_ConstructCopy, fill, val);
                    fill++;
                    left--;
                } while (left != 0);
            }

            end = (SharedRef *)self->last;
            SharedRef *node = pos;
            if (node != end) {
                do {
                    CALL(SharedRef_Assign, node, val);
                    node++;
                } while (node != end);
            }

            self->last = (uint8_t *)end + bytes;
            return;
        }
    }

    /* not enough room: allocate a fresh buffer and rebuild the vector around the insert */
    {
        SharedRef *first = (SharedRef *)self->first;
        uint32_t old_size = 0;
        if (first != 0) {
            old_size = (uint32_t)ArithShift4((uint32_t)last - (uint32_t)first);
        }

        uint32_t max_count = (first != 0 && count < old_size) ? old_size : count;
        uint32_t alloc_count = max_count + old_size;
        if (alloc_count & 0x80000000u) {
            alloc_count = 0;
        }

        SharedRef *new_first = (SharedRef *)CALL(Mem_Alloc, alloc_count << 4);

        /* copy the part before pos */
        SharedRef *dst = new_first;
        SharedRef *src = first;
        while (src != pos) {
            CALL(SharedRef_ConstructCopy, dst, src);
            src++;
            dst++;
        }

        /* copy the new run */
        SharedRef *fill = dst;
        for (uint32_t left = count; left != 0; left--) {
            CALL(SharedRef_ConstructCopy, fill, val);
            fill++;
        }

        /* copy the part from pos on */
        SharedRef *suffix_dst = dst + count;
        SharedRef *suffix_src = pos;
        SharedRef *old_last = (SharedRef *)self->last;
        if (suffix_src != old_last) {
            SharedRef *sdst = suffix_dst;
            do {
                CALL(SharedRef_ConstructCopy, sdst, suffix_src);
                suffix_src++;
                sdst++;
            } while (suffix_src != old_last);
        }

        /* destroy the old nodes and give the old buffer back */
        SharedRef *node = (SharedRef *)self->first;
        SharedRef *old_end = (SharedRef *)self->last;
        while (node != old_end) {
            VCALL(node, 0, 0);
            node++;
        }

        CALL(Mem_Free, first);

        self->end = (uint8_t *)new_first + (alloc_count << 4);
        self->first = (uint8_t *)new_first;

        if (first != 0) {
            uint32_t final_size = (uint32_t)ArithShift4((uint32_t)self->last - (uint32_t)first);
            self->last = (uint8_t *)new_first + ((final_size + count) << 4);
        } else {
            self->last = (uint8_t *)new_first + (count << 4);
        }
    }
}
