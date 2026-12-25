#include "../types/std.h"

/* assigns one shared reference to another, written out by the compiler */
static void SharedRef_AssignInline(SharedRef *dst, SharedRef *src)
{
    VCALL(dst, 4);
    if (src->next) {
        dst->next = src;
        dst->prev = src->prev;
        src->prev->next = dst;
        src->prev = dst;
    }
    dst->obj = src->obj;
}

/* std::vector<SharedRef>::insert(pos, n, value) */
GAME_FN(0x44b2a0, THISCALL, void, Vector_InsertReplayEvents,
        (Vector *self, uint32_t pos, uint32_t n, uint32_t value)) {
    uint32_t last = FIELD(uint32_t, self, 8);
    if ((uint32_t)(((int32_t)(FIELD(uint32_t, self, 0xc) - last)) >> 4) < n) {
        /* no room: everything moves into a new buffer */
        uint32_t first = FIELD(uint32_t, self, 4);
        uint32_t grow;
        int32_t count, alloc_count;
        uint32_t block, from, fill, out, old_last, old_first;
        if (first == 0 || n >= (uint32_t)(((int32_t)(last - first)) >> 4))
            grow = n;
        else
            grow = (uint32_t)(((int32_t)(last - first)) >> 4);
        if (first == 0)
            count = (int32_t)grow;
        else
            count = (int32_t)(grow + (uint32_t)(((int32_t)(last - first)) >> 4));
        alloc_count = count;
        if (alloc_count < 0)
            alloc_count = 0;
        block = CALL(Mem_Alloc, (uint32_t)alloc_count << 4);
        out = block;
        for (from = FIELD(uint32_t, self, 4); from != pos; from += sizeof(SharedRef)) {
            CALL(SharedRef_CopyReplayEvent, out, from);
            out += sizeof(SharedRef);
        }
        fill = out;
        for (uint32_t i = n; i != 0; i--) {
            CALL(SharedRef_CopyReplayEvent, fill, value);
            fill += sizeof(SharedRef);
        }
        out = (n << 4) + out;
        old_last = FIELD(uint32_t, self, 8);
        for (from = pos; from != old_last; from += sizeof(SharedRef)) {
            CALL(SharedRef_CopyReplayEvent, out, from);
            out += sizeof(SharedRef);
        }
        old_last = FIELD(uint32_t, self, 8);
        for (from = FIELD(uint32_t, self, 4); from != old_last; from += sizeof(SharedRef))
            VCALL(from, 0, 0);
        CALL(Mem_Free, FIELD(uint32_t, self, 4));
        old_first = FIELD(uint32_t, self, 4);
        FIELD(uint32_t, self, 0xc) = (((uint32_t)count << 4) + block);
        if (old_first != 0) {
            FIELD(uint32_t, self, 4) = block;
            FIELD(uint32_t, self, 8) = (((((uint32_t)((int32_t)(FIELD(uint32_t, self, 8) - old_first) >> 4)) + n) << 4)
                                       + block);
        } else {
            FIELD(uint32_t, self, 4) = block;
            FIELD(uint32_t, self, 8) = ((n << 4) + block);
        }
        return;
    }
    if ((uint32_t)(((int32_t)(last - pos)) >> 4) < n) {
        /* the moved tail runs past the old end: copy it there, fill the rest, assign over the old tail */
        uint32_t size = n << 4;
        uint32_t from, to, tail, rest;
        to = pos + size;
        for (from = pos; from != last; from += sizeof(SharedRef)) {
            CALL(SharedRef_CopyReplayEvent, to, from);
            to += sizeof(SharedRef);
        }
        tail = FIELD(uint32_t, self, 8);
        rest = n - (uint32_t)(((int32_t)(tail - pos)) >> 4);
        do {
            CALL(SharedRef_CopyReplayEvent, tail, value);
            tail += sizeof(SharedRef);
            rest--;
        } while (rest != 0);
        tail = FIELD(uint32_t, self, 8);
        for (from = pos; from != tail; from += sizeof(SharedRef))
            CALL(SharedRef_Assign, from, value);
        FIELD(uint32_t, self, 8) = (FIELD(uint32_t, self, 8) + size);
        return;
    }
    if (n != 0) {
        /* copy the last n to the end, shift the rest up, write value into the gap */
        uint32_t size = n << 4;
        uint32_t src = last - size;
        uint32_t dst = last;
        uint32_t to, from;
        while (src != last) {
            CALL(SharedRef_CopyReplayEvent, dst, src);
            src += sizeof(SharedRef);
            dst += sizeof(SharedRef);
        }
        to = FIELD(uint32_t, self, 8);
        from = to - size;
        if (pos != from) {
            do {
                from -= sizeof(SharedRef);
                to -= sizeof(SharedRef);
                if (to != from)
                    SharedRef_AssignInline((SharedRef *)to, (SharedRef *)from);
            } while (from != pos);
        }
        uint32_t stop = pos + size;
        for (uint32_t gap = pos; gap != stop; gap += sizeof(SharedRef)) {
            if (gap != value)
                SharedRef_AssignInline((SharedRef *)gap, (SharedRef *)value);
        }
        FIELD(uint32_t, self, 8) = (FIELD(uint32_t, self, 8) + size);
    }
}
