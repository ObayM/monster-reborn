#include "../types/std.h"

/* SharedRef assignment written out: the slot lets go of its object (slot 4) and joins the other's ring */
static void Ref_Assign(SharedRef *to, SharedRef *from) {
    VCALL(to, 4);
    if (from->next) {
        to->next = from;
        to->prev = from->prev;
        from->prev->next = to;
        from->prev = to;
    }
    to->obj = from->obj;
}

/* a Vector with its positions read as numbers, as the original's code does */
typedef struct {
    uint32_t alloc;
    uint32_t first;
    uint32_t last;
    uint32_t end;
} Elements;

/* std::vector::insert of n copies of *value at pos, for 16 byte references to numbers */
GAME_FN(0x478c70, THISCALL, void, Vector_InsertNumberRefs, (Elements *self, uint8_t *pos, uint32_t n, uint8_t *value)) {
    uint8_t *last = (uint8_t *)self->last;

    if ((uint32_t)((int32_t)(self->end - (uint32_t)last) >> 4) < n) {
        /* no room: move everything to a new block */
        uint8_t *first = (uint8_t *)self->first;
        uint32_t grow = !first || n >= (uint32_t)((last - first) >> 4) ? n : (uint32_t)((last - first) >> 4);
        uint32_t size = first ? (last - first) >> 4 : 0;
        uint32_t room = grow + size;
        uint32_t wanted = (int32_t)room < 0 ? 0 : room;
        uint8_t *memory = (uint8_t *)CALL(Mem_Alloc, wanted << 4);

        uint8_t *to = memory;
        for (uint8_t *from = (uint8_t *)self->first; from != pos; from += 16) {
            CALL(SharedRef_CopyNumber, to, from);
            to += 16;
        }
        uint8_t *slot = to;
        for (uint32_t left = n; left != 0; left--) {
            CALL(SharedRef_CopyNumber, slot, value);
            slot += 16;
        }
        to += n * 16;
        last = (uint8_t *)self->last;
        for (uint8_t *from = pos; from != last; from += 16) {
            CALL(SharedRef_CopyNumber, to, from);
            to += 16;
        }

        uint8_t *old_last = (uint8_t *)self->last;
        for (uint8_t *old = (uint8_t *)self->first; old != old_last; old += 16)
            VCALL(old, 0, 0);
        CALL(Mem_Free, self->first);
        first = (uint8_t *)self->first;
        self->end = (uint32_t)memory + room * 16;
        if (!first) {
            self->first = (uint32_t)memory;
            self->last = (uint32_t)memory + n * 16;
        } else {
            self->first = (uint32_t)memory;
            self->last = (uint32_t)memory + (((int32_t)(self->last - (uint32_t)first) >> 4) + n) * 16;
        }
        return;
    }

    if ((uint32_t)((last - pos) >> 4) < n) {
        /* what follows pos moves past the old end */
        uint32_t bytes = n * 16;
        uint8_t *to = pos + bytes;
        for (uint8_t *from = pos; from != last; from += 16) {
            CALL(SharedRef_CopyNumber, to, from);
            to += 16;
        }
        uint8_t *slot = (uint8_t *)self->last;
        for (uint32_t left = n - (uint32_t)((slot - pos) >> 4); left != 0; left--) {
            CALL(SharedRef_CopyNumber, slot, value);
            slot += 16;
        }
        uint8_t *old_last = (uint8_t *)self->last;
        for (uint8_t *at = pos; at != old_last; at += 16)
            CALL(SharedRef_Assign, at, value);
        self->last += bytes;
        return;
    }

    if (n == 0)
        return;

    uint32_t bytes = n * 16;
    uint8_t *to = last;
    for (uint8_t *from = last - bytes; from != last; from += 16) {
        CALL(SharedRef_CopyNumber, to, from);
        to += 16;
    }
    uint8_t *back = (uint8_t *)self->last;
    for (uint8_t *from = back - bytes; from != pos;) {
        from -= 16;
        back -= 16;
        if (back != from)
            Ref_Assign((SharedRef *)back, (SharedRef *)from);
    }
    uint8_t *limit = pos + bytes;
    for (uint8_t *at = pos; at != limit; at += 16) {
        if (at != value)
            Ref_Assign((SharedRef *)at, (SharedRef *)value);
    }
    self->last += bytes;
}
