#include "../decomp.h"

/* the assign step of a shared_ptr copy assignment, inlined by the compiler */
static void SharedRef_AssignInline(uint32_t dst, uint32_t src) {
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, dst, 0), 4), dst);
    if (FIELD(uint32_t, src, 8) != 0) {
        FIELD(uint32_t, dst, 8) = src;
        FIELD(uint32_t, dst, 0xc) = FIELD(uint32_t, src, 0xc);
        FIELD(uint32_t, FIELD(uint32_t, src, 0xc), 8) = dst;
        FIELD(uint32_t, src, 0xc) = dst;
    }
    FIELD(uint32_t, dst, 4) = FIELD(uint32_t, src, 4);
}

/* vector<SharedRef>::insert(pos, n, value): fill insert, element size 0x10 */
GAME_FN(0x44b2a0, THISCALL, void, Vector_InsertReplayEvents, (uint32_t self, uint32_t pos, uint32_t n, uint32_t value)) {
    uint32_t last = FIELD(uint32_t, self, 8);
    if ((uint32_t)(((int32_t)(FIELD(uint32_t, self, 0xc) - last)) >> 4) < n) {
        uint32_t first = FIELD(uint32_t, self, 4);
        uint32_t grow;
        int32_t count, alloc_count;
        uint32_t block, from, fill, out, last2, old_first;
        uint32_t i;
        if (first == 0 || n >= (uint32_t)(((int32_t)(last - first)) >> 4))
            grow = n;
        else
            grow = (uint32_t)(((int32_t)(last - first)) >> 4);
        if (first == 0)
            count = (int32_t)grow;
        else
            count = (int32_t)(grow + (uint32_t)(((int32_t)(last - first)) >> 4));
        alloc_count = count;
        if (alloc_count < 0) alloc_count = 0;
        block = CALL(Mem_Alloc, (uint32_t)alloc_count << 4);
        out = block;
        for (from = FIELD(uint32_t, self, 4); from != pos; from += 0x10) {
            CALL(SharedRef_CopyReplayEvent, out, from);
            out += 0x10;
        }
        fill = out;
        for (i = n; i != 0; i--) {
            CALL(SharedRef_CopyReplayEvent, fill, value);
            fill += 0x10;
        }
        out = (n << 4) + out;
        last2 = FIELD(uint32_t, self, 8);
        for (from = pos; from != last2; from += 0x10) {
            CALL(SharedRef_CopyReplayEvent, out, from);
            out += 0x10;
        }
        last2 = FIELD(uint32_t, self, 8);
        for (from = FIELD(uint32_t, self, 4); from != last2; from += 0x10) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, from, 0), 0), from, 0);
        }
        CALL(Mem_Free, FIELD(uint32_t, self, 4));
        old_first = FIELD(uint32_t, self, 4);
        FIELD(uint32_t, self, 0xc) = ((uint32_t)count << 4) + block;
        if (old_first != 0) {
            FIELD(uint32_t, self, 4) = block;
            FIELD(uint32_t, self, 8) = ((((uint32_t)((int32_t)(FIELD(uint32_t, self, 8) - old_first) >> 4)) + n) << 4) + block;
        } else {
            FIELD(uint32_t, self, 4) = block;
            FIELD(uint32_t, self, 8) = (n << 4) + block;
        }
        return;
    }
    if ((uint32_t)(((int32_t)(last - pos)) >> 4) < n) {
        /* the shifted tail would run past last: copy what fits, fill the rest with value, assign value over the old tail */
        uint32_t off = n << 4;
        uint32_t from, to, tail, rest;
        to = pos + off;
        for (from = pos; from != last; from += 0x10) {
            CALL(SharedRef_CopyReplayEvent, to, from);
            to += 0x10;
        }
        tail = FIELD(uint32_t, self, 8);
        rest = n - (uint32_t)(((int32_t)(tail - pos)) >> 4);
        do {
            CALL(SharedRef_CopyReplayEvent, tail, value);
            tail += 0x10;
            rest--;
        } while (rest != 0);
        tail = FIELD(uint32_t, self, 8);
        for (from = pos; from != tail; from += 0x10) {
            CALL(SharedRef_Assign, from, value);
        }
        FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + off;
        return;
    }
    if (n != 0) {
        /* everything fits: copy the last n elements to the end, shift the rest up by assignment, write value into the gap */
        uint32_t off = n << 4;
        uint32_t src = last - off;
        uint32_t dst = last;
        uint32_t to, from, p, stop;
        while (src != last) {
            CALL(SharedRef_CopyReplayEvent, dst, src);
            src += 0x10;
            dst += 0x10;
        }
        to = FIELD(uint32_t, self, 8);
        from = to - off;
        if (pos != from) {
            do {
                from -= 0x10;
                to -= 0x10;
                if (to != from)
                    SharedRef_AssignInline(to, from);
            } while (from != pos);
        }
        stop = pos + off;
        for (p = pos; p != stop; p += 0x10) {
            if (p != value)
                SharedRef_AssignInline(p, value);
        }
        FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + off;
    }
}
