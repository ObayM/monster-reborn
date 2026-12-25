#include "../decomp.h"

/* how many whole words lie between two addresses */
static int32_t WordsBetween(const void *from, const void *to) {
    return (int32_t)((const uint8_t *)to - (const uint8_t *)from) >> 2;
}

/* the Vector of the headers with its pointers as plain addresses */
typedef struct WordVector {
    uint32_t alloc;         /* 0x00 */
    uint32_t first;         /* 0x04 */
    uint32_t last;          /* 0x08 */
    uint32_t end;           /* 0x0c */
} WordVector;

/* vector<uint32_t>::_Insert_n: make room at pos and fill it with n copies of *val */
GAME_FN(0x43c2d0, THISCALL, void, Vector_InsertN32, (WordVector *self, uint32_t *pos, uint32_t n, uint32_t *val)) {
    uint32_t *first = (uint32_t *)self->first;
    uint32_t *last = (uint32_t *)self->last;
    uint32_t *end = (uint32_t *)self->end;

    if ((uint32_t)WordsBetween(last, end) >= n) {
        if ((uint32_t)WordsBetween(pos, last) < n) {
            uint32_t *tail = pos + n;
            for (uint32_t *src = pos; src != last; src++) {
                if (tail) *tail = *src;
                tail++;
            }
            uint32_t *fill = (uint32_t *)self->last;
            for (uint32_t count = n - (uint32_t)WordsBetween(pos, fill); count != 0; count--) {
                if (fill) *fill = *val;
                fill++;
            }
            fill = (uint32_t *)self->last;
            for (uint32_t *at = pos; at != fill; at++) *at = *val;
            self->last += n * 4;
            return;
        }
        if (n != 0) {
            /* move the last n elements out of the way, then shift the rest back */
            uint32_t *tail = last;
            for (uint32_t *src = last - n; src != last; src++) {
                if (tail) *tail = *src;
                tail++;
            }
            uint32_t *fill = (uint32_t *)self->last;
            uint32_t *src = fill - n;
            while (pos != src) *--fill = *--src;
            uint32_t *stop = pos + n;
            for (uint32_t *at = pos; at != stop; at++) *at = *val;
            self->last += n * 4;
        }
        return;
    }

    uint32_t grow;
    if (first != 0) {
        uint32_t size = (uint32_t)WordsBetween(first, last);
        grow = n < size ? size : n;
    } else {
        grow = n;
    }
    int32_t size = first == 0 ? 0 : WordsBetween(first, last);
    int32_t total = size + (int32_t)grow;
    int32_t alloc = total < 0 ? 0 : total;
    uint32_t *fresh = (uint32_t *)CALL(Mem_Alloc, alloc * 4);
    uint32_t *out = fresh;
    for (uint32_t *src = (uint32_t *)self->first; src != pos; src++) {
        if (out) *out = *src;
        out++;
    }
    uint32_t *fill = out;
    for (uint32_t count = n; count != 0; count--) {
        if (fill) *fill = *val;
        fill++;
    }
    uint32_t *old_last = (uint32_t *)self->last;
    uint32_t *tail = out + n;
    for (uint32_t *src = pos; src != old_last; src++) {
        if (tail) *tail = *src;
        tail++;
    }
    CALL(Mem_Free, self->first);
    self->end = (uint32_t)(fresh + total);
    uint32_t *old = (uint32_t *)self->first;
    if (old == 0) {
        self->first = (uint32_t)fresh;
        self->last = (uint32_t)(fresh + n);
        return;
    }
    self->first = (uint32_t)fresh;
    self->last = (uint32_t)(fresh + (WordsBetween(old, (void *)self->last) + (int32_t)n));
}
