#include "../decomp.h"

/* vector<16-byte element>::insert(pos, n, const &value): fill-insert of n copies */
GAME_FN(0x41ea20, THISCALL, void, Vector_InsertCardViews, (uint32_t self, uint32_t pos, uint32_t count, uint32_t value)) {
    uint32_t last = FIELD(uint32_t, self, 8);
    if (count <= (uint32_t)(((int32_t)(FIELD(uint32_t, self, 0xc) - last)) >> 4)) {
        if (count <= (uint32_t)(((int32_t)(last - pos)) >> 4)) {
            if (count != 0) {
                /* move the last count elements past the end first, they are rewritten below */
                uint32_t dst = last;
                uint32_t src = last - count * 16;
                while (src != last) {
                    CALL(SharedRef_CopyCardView, dst, src);
                    dst += 16;
                    src += 16;
                }
                uint32_t back = FIELD(uint32_t, self, 8);
                uint32_t from = back - count * 16;
                while (pos != from) {
                    from -= 16;
                    back -= 16;
                    if (back != from) {
                        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, back, 0), 4), back);
                        if (FIELD(uint32_t, from, 8) != 0) {
                            FIELD(uint32_t, back, 8) = from;
                            FIELD(uint32_t, back, 0xc) = FIELD(uint32_t, from, 0xc);
                            FIELD(uint32_t, FIELD(uint32_t, from, 0xc), 8) = back;
                            FIELD(uint32_t, from, 0xc) = back;
                        }
                        FIELD(uint32_t, back, 4) = FIELD(uint32_t, from, 4);
                    }
                }
                uint32_t p = pos;
                uint32_t stop = pos + count * 16;
                while (p != stop) {
                    if (p != value) {
                        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, p, 0), 4), p);
                        if (FIELD(uint32_t, value, 8) != 0) {
                            FIELD(uint32_t, p, 8) = value;
                            FIELD(uint32_t, p, 0xc) = FIELD(uint32_t, value, 0xc);
                            FIELD(uint32_t, FIELD(uint32_t, value, 0xc), 8) = p;
                            FIELD(uint32_t, value, 0xc) = p;
                        }
                        FIELD(uint32_t, p, 4) = FIELD(uint32_t, value, 4);
                    }
                    p += 16;
                }
                FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + count * 16;
            }
            return;
        } else {
            /* the tail after pos is shorter than count: move it to the end, fill the rest from value */
            uint32_t dst = pos + count * 16;
            uint32_t p = pos;
            while (p != last) {
                CALL(SharedRef_CopyCardView, dst, p);
                dst += 16;
                p += 16;
            }
            uint32_t fill = FIELD(uint32_t, self, 8);
            uint32_t remaining = count - (uint32_t)(((int32_t)(fill - pos)) >> 4);
            while (remaining != 0) {
                CALL(SharedRef_CopyCardView, fill, value);
                fill += 16;
                remaining--;
            }
            uint32_t stop = FIELD(uint32_t, self, 8);
            p = pos;
            while (p != stop) {
                CALL(SharedRef_Assign, p, value);
                p += 16;
            }
            FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + count * 16;
            return;
        }
    } else {
        /* not enough spare room: build the new contents in a fresh buffer */
        uint32_t first = FIELD(uint32_t, self, 4);
        uint32_t grown, size, total, alloc, fresh, p, dst, fill;
        int32_t clamped;
        grown = count;
        if (first != 0) {
            uint32_t current = (uint32_t)(((int32_t)(last - first)) >> 4);
            if (!(count < current)) grown = count; else grown = current;
        }
        if (first == 0) size = 0;
        else size = (uint32_t)(((int32_t)(last - first)) >> 4);
        total = grown + size;
        clamped = (int32_t)total;
        if (clamped < 0) clamped = 0;
        alloc = CALL(Mem_Alloc, (uint32_t)clamped << 4);
        fresh = alloc;
        dst = alloc;
        for (p = FIELD(uint32_t, self, 4); p != pos; p += 16) {
            CALL(SharedRef_CopyCardView, dst, p);
            dst += 16;
        }
        {
            uint32_t tail = dst;
            uint32_t left = count;
            while (left != 0) {
                CALL(SharedRef_CopyCardView, tail, value);
                tail += 16;
                left--;
            }
        }
        dst = count * 16 + dst;
        fill = FIELD(uint32_t, self, 8);
        for (p = pos; p != fill; p += 16) {
            CALL(SharedRef_CopyCardView, dst, p);
            dst += 16;
        }
        fill = FIELD(uint32_t, self, 8);
        for (p = FIELD(uint32_t, self, 4); p != fill; p += 16) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, p, 0), 0), p, 0);
        }
        CALL(Mem_Free, FIELD(uint32_t, self, 4));
        first = FIELD(uint32_t, self, 4);
        FIELD(uint32_t, self, 0xc) = total * 16 + fresh;
        if (first != 0) {
            FIELD(uint32_t, self, 4) = fresh;
            FIELD(uint32_t, self, 8) = ((uint32_t)(((int32_t)(FIELD(uint32_t, self, 8) - first)) >> 4) + count) * 16 + fresh;
            return;
        }
        FIELD(uint32_t, self, 4) = fresh;
        FIELD(uint32_t, self, 8) = count * 16 + fresh;
        return;
    }
}
