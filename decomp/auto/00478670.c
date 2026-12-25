#include "../decomp.h"

typedef struct ShElem ShElem;
struct ShElem {
    void *vtbl;     /* 0x00 */
    uint32_t obj;   /* 0x04 */
    ShElem *next;   /* 0x08 */
    ShElem *prev;   /* 0x0c */
};
_Static_assert(offsetof(ShElem, obj) == 4 && offsetof(ShElem, next) == 8 && offsetof(ShElem, prev) == 0xc, "ShElem");

static void ShElem_AssignInl_478670(ShElem *dst, ShElem *src) {
    CALL_THIS(((uint32_t *)dst->vtbl)[1], dst);
    if (src->next) {
        dst->next = src;
        dst->prev = src->prev;
        src->prev->next = dst;
        src->prev = dst;
    }
    dst->obj = src->obj;
}

/* vector<ShElem>::insert(pos, count, value) with 16-byte elements */
GAME_FN(0x478670, THISCALL, void, Vector8_InsertCopies, (uint32_t *self, ShElem *pos, uint32_t count, ShElem *value)) {
    ShElem *last = (ShElem *)self[2];
    if ((uint32_t)(((int32_t)((char *)self[3] - (char *)last)) >> 4) < count) {
        /* not enough room: allocate a bigger array and rebuild it around the inserted copies */
        ShElem *first = (ShElem *)self[1];
        uint32_t grow;
        int32_t size, total, alloc;
        ShElem *buf, *dst, *src, *end;
        if (first == 0) {
            grow = count;
        } else {
            uint32_t old_size = (uint32_t)(((int32_t)((char *)last - (char *)first)) >> 4);
            grow = (count < old_size) ? old_size : count;
        }
        if (first == 0) size = 0;
        else size = ((int32_t)((char *)last - (char *)first)) >> 4;
        total = (int32_t)grow + size;
        alloc = total < 0 ? 0 : total;
        buf = (ShElem *)CALL(Mem_Alloc, (uint32_t)alloc << 4);
        dst = buf;
        for (src = (ShElem *)self[1]; src != pos; src++) {
            CALL(SharedRef_CopyArray, dst, src);
            dst++;
        }
        {
            ShElem *fill = dst;
            uint32_t left = count;
            if (left != 0) {
                while (left != 0) {
                    CALL(SharedRef_CopyArray, fill, value);
                    fill++;
                    left--;
                }
            }
        }
        dst = dst + count;
        end = (ShElem *)self[2];
        for (src = pos; src != end; src++) {
            CALL(SharedRef_CopyArray, dst, src);
            dst++;
        }
        end = (ShElem *)self[2];
        for (src = (ShElem *)self[1]; src != end; src++) {
            CALL_THIS(((uint32_t *)src->vtbl)[0], src, 0);
        }
        CALL(Mem_Free, self[1]);
        {
            uint32_t old_first = self[1];
            self[3] = ((uint32_t)total << 4) + (uint32_t)buf;
            if (old_first == 0) {
                self[1] = (uint32_t)buf;
                self[2] = (count << 4) + (uint32_t)buf;
            } else {
                self[1] = (uint32_t)buf;
                self[2] = ((uint32_t)((((int32_t)(self[2] - old_first)) >> 4) + (int32_t)count) << 4) + (uint32_t)buf;
            }
        }
        return;
    }
    if ((uint32_t)(((int32_t)((char *)last - (char *)pos)) >> 4) < count) {
        /* the inserted copies reach past the end: copy the tail up, fill the rest with value */
        uint32_t bytes = count << 4;
        ShElem *src, *dst, *end;
        uint32_t left;
        dst = (ShElem *)((char *)pos + bytes);
        for (src = pos; src != last; src++) {
            CALL(SharedRef_CopyArray, dst, src);
            dst++;
        }
        end = (ShElem *)self[2];
        left = count - (uint32_t)(((int32_t)((char *)end - (char *)pos)) >> 4);
        while (left != 0) {
            CALL(SharedRef_CopyArray, end, value);
            end++;
            left--;
        }
        end = (ShElem *)self[2];
        for (src = pos; src != end; src++) {
            CALL(SharedRef_Assign, src, value);
        }
        self[2] = self[2] + bytes;
        return;
    }
    if (count != 0) {
        /* everything fits: shift the tail up from the end, then write value into the gap */
        uint32_t bytes = count << 4;
        ShElem *src = (ShElem *)((char *)last - bytes);
        ShElem *dst = last;
        ShElem *p, *limit;
        for (p = src; p != last; p++) {
            CALL(SharedRef_CopyArray, dst, p);
            dst++;
        }
        dst = (ShElem *)self[2];
        src = (ShElem *)((char *)dst - bytes);
        while (pos != src) {
            src--;
            dst--;
            if (dst != src) ShElem_AssignInl_478670(dst, src);
        }
        limit = (ShElem *)((char *)pos + bytes);
        for (p = pos; p != limit; p++) {
            if (p != value) ShElem_AssignInl_478670(p, value);
        }
        self[2] = self[2] + bytes;
    }
}
