#include "../types/std.h"

/* std::vector<char>::_Insert_n: make room at pos and fill it with n copies of *val */
GAME_FN(0x45bc20, THISCALL, void, Vector_InsertBytes, (Vector *self, uint8_t *pos, uint32_t n, uint8_t *val)) {
    uint8_t *last = self->last;
    if (n <= (uint32_t)(self->end - last)) {
        if ((uint32_t)(last - pos) < n) {
            /* the elements after pos land past the old end, so they can be copied forwards */
            uint8_t *tail = pos + n;
            if (pos != last) {
                uint8_t *src = tail - n;
                do {
                    if (tail) *tail = *src;
                    tail++; src++;
                } while (src != last);
            }
            uint8_t *fill = self->last;
            uint32_t count = (uint32_t)(pos - fill) + n;
            while (count != 0) {
                if (fill) *fill = *val;
                fill++; count--;
            }
            fill = self->last;
            for (; pos != fill; pos++) *pos = *val;
        } else {
            if (n == 0) return;
            /* move the last n elements out of the way, then shift the rest back */
            uint8_t *tail = last;
            for (uint8_t *src = last - n; src != last; src++) {
                if (tail) *tail = *src;
                tail++;
            }
            uint8_t *fill = self->last;
            uint8_t *src = fill - n;
            while (pos != src) {
                fill--;
                *fill = src[-1];
                src--;
            }
            uint8_t *stop = pos + n;
            for (; pos != stop; pos++) *pos = *val;
        }
        self->last += n;
        return;
    }

    /* not enough room left: get a bigger buffer and move everything over */
    uint8_t *first = self->first;
    int32_t grow, total, alloc;
    if (first == 0 || (uint32_t)(last - first) <= n) grow = (int32_t)n;
    else grow = (int32_t)(last - first);
    total = (first == 0 ? 0 : (int32_t)(last - first)) + grow;
    alloc = total < 0 ? 0 : total;
    uint8_t *fresh = (uint8_t *)CALL(Mem_Alloc, alloc);
    uint8_t *out = fresh;
    for (uint8_t *src = self->first; src != pos; src++) {
        if (out) *out = *src;
        out++;
    }
    for (uint32_t count = n; count != 0; count--) {
        if (out) *out = *val;
        out++;
    }
    uint8_t *oldlast = self->last;
    if (pos != oldlast) {
        uint8_t *src = pos;
        do {
            if (out) *out = *src;
            out++; src++;
        } while (src != oldlast);
    }
    CALL(Mem_Free, self->first);
    self->end = fresh + total;
    first = self->first;
    self->first = fresh;
    if (first != 0) {
        self->last = fresh + (self->last - first) + n;
        return;
    }
    self->last = fresh + n;
}
