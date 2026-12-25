#include "../types/std.h"

/* empties dst and joins it to src's ring */
static void Ref_Assign(uint32_t dst, uint32_t src)
{
    if (dst == src)
        return;
    VCALL(dst, 4);
    SharedRef *to = (SharedRef *)dst;
    SharedRef *ref = (SharedRef *)src;
    if (ref->next != NULL) {
        to->next = ref;
        to->prev = ref->prev;
        ref->prev->next = to;
        ref->prev = to;
    }
    to->obj = ref->obj;
}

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
                    Ref_Assign(back, from);
                }
                uint32_t p = pos;
                uint32_t stop = pos + count * 16;
                while (p != stop) {
                    Ref_Assign(p, value);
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
        Vector *vector = (Vector *)self;
        /* not enough spare room: build the new contents in a fresh buffer */
        SharedRef *old_end = (SharedRef *)last;
        SharedRef *first = (SharedRef *)vector->first;
        uint32_t grown = count;
        if (first != NULL && count < (uint32_t)(old_end - first))
            grown = old_end - first;
        uint32_t size = first == NULL ? 0 : old_end - first;
        uint32_t total = grown + size;
        int32_t room = (int32_t)total;
        if (room < 0)
            room = 0;
        SharedRef *fresh = (SharedRef *)CALL(Mem_Alloc, (uint32_t)room * sizeof(SharedRef));

        SharedRef *dst = fresh;
        for (SharedRef *src = (SharedRef *)vector->first; src != (SharedRef *)pos; src++)
            CALL(SharedRef_CopyCardView, dst++, src);
        SharedRef *tail = dst;
        for (uint32_t left = count; left != 0; left--)
            CALL(SharedRef_CopyCardView, tail++, value);
        dst += count;
        SharedRef *old_last = (SharedRef *)vector->last;
        for (SharedRef *src = (SharedRef *)pos; src != old_last; src++)
            CALL(SharedRef_CopyCardView, dst++, src);

        old_last = (SharedRef *)vector->last;
        for (SharedRef *src = (SharedRef *)vector->first; src != old_last; src++)
            VCALL(src, 0, 0);
        CALL(Mem_Free, vector->first);

        first = (SharedRef *)vector->first;
        vector->end = (uint8_t *)(fresh + total);
        if (first != NULL) {
            vector->first = (uint8_t *)fresh;
            vector->last = (uint8_t *)(fresh + ((uint32_t)((SharedRef *)vector->last - first) + count));
            return;
        }
        vector->first = (uint8_t *)fresh;
        vector->last = (uint8_t *)(fresh + count);
    }
}
