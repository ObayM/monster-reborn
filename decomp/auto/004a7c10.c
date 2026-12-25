#include "../types/std.h"

typedef struct Vec16Vec {
    uint32_t field0; /* 0x00 */
    uint32_t first;  /* 0x04 */
    uint32_t last;   /* 0x08 */
    uint32_t end;    /* 0x0c */
} Vec16Vec;
_Static_assert(offsetof(Vec16Vec, first) == 4 &&
               offsetof(Vec16Vec, last) == 8 &&
               offsetof(Vec16Vec, end) == 0xc, "Vec16Vec");

/* one 16 byte element, at plain addresses */
static inline void CopyRef(uint32_t to, uint32_t from) {
    SharedRef *out = (SharedRef *)to;
    const SharedRef *in = (const SharedRef *)from;
    out->vtbl = in->vtbl;
    out->obj = in->obj;
    out->next = in->next;
    out->prev = in->prev;
}

/* std::uninitialized_copy, returns one past the last element written */
static inline uint32_t ConstructCopies(uint32_t first, uint32_t end, uint32_t to) {
    while (first != end) {
        if (to != 0)
            CopyRef(to, first);
        first += sizeof(SharedRef);
        to += sizeof(SharedRef);
    }
    return to;
}

/* std::uninitialized_fill_n */
static inline void ConstructFill(uint32_t to, uint32_t count, uint32_t value) {
    for (; count != 0; count--) {
        if (to != 0)
            CopyRef(to, value);
        to += sizeof(SharedRef);
    }
}

/* std::fill */
static inline void Fill(uint32_t first, uint32_t end, uint32_t value) {
    for (; first != end; first += sizeof(SharedRef))
        CopyRef(first, value);
}

/* std::vector<16-byte element>::insert(pos, count, value) */
GAME_FN(0x4a7c10, THISCALL, void, Vector_InsertRectRefs,
        (Vec16Vec *self, uint32_t pos, uint32_t count, uint32_t value)) {
    uint32_t last = self->last;
    int32_t spare = ((int32_t)(self->end - last)) >> 4;

    if ((uint32_t)spare >= count) {
        int32_t tail_count = ((int32_t)(last - pos)) >> 4;

        if ((uint32_t)tail_count >= count) {
            /* enough elements after pos: shift the tail right, then fill the gap at pos */
            if (count == 0)
                return;

            uint32_t bytes = count << 4;
            ConstructCopies(last - bytes, last, last);

            uint32_t tail_src = self->last - bytes;
            uint32_t tail_dst = self->last;
            while (tail_src != pos) {
                tail_src -= 16;
                tail_dst -= 16;
                CopyRef(tail_dst, tail_src);
            }

            Fill(pos, bytes + pos, value);

            self->last = self->last + bytes;
            return;
        } else {
            /* the shifted tail runs past the end, part of count fills the space there */
            uint32_t bytes = count << 4;
            ConstructCopies(pos, last, pos + bytes);

            uint32_t old_last = self->last;
            uint32_t moved = ((int32_t)(old_last - pos)) >> 4;
            ConstructFill(old_last, count - moved, value);
            Fill(pos, self->last, value);

            self->last = self->last + bytes;
            return;
        }
    } else {
        /* not enough room: allocate a bigger buffer and move everything over */
        uint32_t old_first = self->first;
        uint32_t size;
        uint32_t grow;

        if (old_first == 0) {
            size = 0;
            grow = count;
        } else {
            size = ((int32_t)(last - old_first)) >> 4;
            grow = (count < size) ? size : count;
        }

        uint32_t room = size + grow;
        uint32_t alloc_count = ((int32_t)room >= 0) ? room : 0;
        uint32_t alloc_bytes = alloc_count << 4;
        uint32_t buffer = CALL(Mem_Alloc, alloc_bytes);

        uint32_t dst = ConstructCopies(self->first, pos, buffer);
        ConstructFill(dst, count, value);

        uint32_t old_last = self->last;
        uint32_t bytes = count << 4;
        ConstructCopies(pos, old_last, dst + bytes);

        CALL(Mem_Free, self->first);

        uint32_t first_now = self->first;
        self->end = buffer + (room << 4);

        if (first_now == 0) {
            self->first = buffer;
            self->last = buffer + (count << 4);
        } else {
            uint32_t last_now = self->last;
            self->first = buffer;
            uint32_t length = (((int32_t)(last_now - first_now)) >> 4) + count;
            self->last = buffer + (length << 4);
        }
    }
}
