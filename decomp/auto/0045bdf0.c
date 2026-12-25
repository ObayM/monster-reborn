#include "../types/std.h"

/* vector<8-byte owned pointer>::insert(pos, n, val): fill-insert of n copies, growing the buffer if needed */
GAME_FN(0x45bdf0, THISCALL, void, Vector_InsertOwned, (Vector *self, char *pos, uint32_t n, char *val)) {
    char *last = (char *)self->last;
    if ((uint32_t)(((char *)self->end - last) >> 3) < n) {
        /* not enough spare room: build a fresh buffer around the inserted copies */
        char *first = (char *)self->first;
        uint32_t count = (uint32_t)((last - first) >> 3);
        uint32_t grow;
        int32_t size, total, alloc;
        if (first == NULL || !(n < count))
            grow = n;
        else
            grow = count;
        if (first == NULL)
            size = 0;
        else
            size = (int32_t)count;
        total = (int32_t)grow + size;
        alloc = total < 0 ? 0 : total;
        char *fresh = (char *)CALL(Mem_Alloc, alloc * 8);
        char *dest = fresh;
        for (char *src = (char *)self->first; src != pos; src += 8) {
            CALL(AutoPtr_MoveConstruct, dest, src);
            dest += 8;
        }
        char *fill = dest;
        for (uint32_t c = n; c != 0; c--) {
            CALL(AutoPtr_MoveConstruct, fill, val);
            fill += 8;
        }
        char *tail = dest + n * 8;
        char *stop = (char *)self->last;
        for (char *src = pos; src != stop; src += 8) {
            CALL(AutoPtr_MoveConstruct, tail, src);
            tail += 8;
        }
        stop = (char *)self->last;
        for (char *src = (char *)self->first; src != stop; src += 8)
            CALL(ThreadTable_FreeSlot, src);
        CALL(Mem_Free, self->first);
        self->end = (uint8_t *)(fresh + total * 8);
        char *old_first = (char *)self->first;
        if (old_first == NULL) {
            self->first = (uint8_t *)fresh;
            self->last = (uint8_t *)(fresh + n * 8);
            return;
        }
        int32_t kept = (int32_t)(((char *)self->last - old_first) >> 3) + (int32_t)n;
        self->first = (uint8_t *)fresh;
        self->last = (uint8_t *)(fresh + kept * 8);
        return;
    }
    if ((uint32_t)((last - pos) >> 3) < n) {
        /* room in the buffer, but not past pos: shift the tail back and fill the gap */
        char *dest = pos + n * 8;
        for (char *src = pos; src != last; src += 8) {
            CALL(AutoPtr_MoveConstruct, dest, src);
            dest += 8;
        }
        char *fill = (char *)self->last;
        int32_t more = (int32_t)n - ((fill - pos) >> 3);
        for (; more != 0; more--) {
            CALL(AutoPtr_MoveConstruct, fill, val);
            fill += 8;
        }
        char *stop = (char *)self->last;
        for (char *src = pos; src != stop; src += 8)
            CALL(AutoPtr_TakeBytes, src, val);
    } else {
        /* room past pos too: shift everything from the end back by n, then overwrite the hole */
        if (n == 0)
            return;
        uint32_t step = n * 8;
        char *dest = last;
        for (char *src = last - step; src != last; src += 8) {
            CALL(AutoPtr_MoveConstruct, dest, src);
            dest += 8;
        }
        char *over = (char *)self->last;
        char *src = over - step;
        if (pos != src) {
            do {
                src -= 8;
                over -= 8;
                CALL(AutoPtr_TakeBytes, over, src);
            } while (src != pos);
        }
        char *limit = pos + step;
        for (char *p = pos; p != limit; p += 8) {
            if (p != val) {
                uint32_t held = FIELD(uint32_t, p, 4);
                uint32_t taken = FIELD(uint32_t, val, 4);
                if (held == taken) {
                    FIELD(uint8_t, p, 0) = FIELD(uint8_t, val, 0);
                    FIELD(uint8_t, val, 0) = 0;
                } else {
                    if (FIELD(uint8_t, p, 0) != 0)
                        CALL(Mem_Free, held);
                    FIELD(uint8_t, p, 0) = FIELD(uint8_t, val, 0);
                    taken = FIELD(uint32_t, val, 4);
                    FIELD(uint8_t, val, 0) = 0;
                    FIELD(uint32_t, p, 4) = taken;
                }
            }
        }
    }
    self->last += n * 8;
}
