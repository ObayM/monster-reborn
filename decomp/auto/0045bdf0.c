#include "../types/image_list.h"

/* move constructs [from, to) at dest, returns where the next one would go */
static OwnedPtr *Construct_Moved(OwnedPtr *dest, OwnedPtr *from, OwnedPtr *to) {
    for (; from != to; from++) {
        CALL(AutoPtr_MoveConstruct, dest, from);
        dest++;
    }
    return dest;
}

static void Construct_Repeated(OwnedPtr *dest, uint32_t count, OwnedPtr *value) {
    for (; count != 0; count--) {
        CALL(AutoPtr_MoveConstruct, dest, value);
        dest++;
    }
}

/* operator= of an OwnedPtr */
static void Assign(OwnedPtr *self, OwnedPtr *other) {
    if (self == other)
        return;
    void *held = self->ptr;
    if (held == other->ptr) {
        self->owns = other->owns;
        other->owns = 0;
        return;
    }
    if (self->owns)
        CALL(Mem_Free, held);
    self->owns = other->owns;
    void *taken = other->ptr;
    other->owns = 0;
    self->ptr = taken;
}

/* std::vector of owned pointers: insert n copies of value before pos */
GAME_FN(0x45bdf0, THISCALL, void, Vector_InsertOwned, (Vector *self, OwnedPtr *pos, uint32_t n, OwnedPtr *value)) {
    OwnedPtr *last = (OwnedPtr *)self->last;
    if ((uint32_t)((OwnedPtr *)self->end - last) < n) {
        OwnedPtr *first = (OwnedPtr *)self->first;
        uint32_t count = (uint32_t)(last - first);
        uint32_t grow = first == NULL || !(n < count) ? n : count;
        int32_t size = first == NULL ? 0 : (int32_t)count;
        int32_t total = (int32_t)grow + size;
        OwnedPtr *fresh = (OwnedPtr *)CALL(Mem_Alloc, (total < 0 ? 0 : total) * sizeof(OwnedPtr));

        OwnedPtr *gap = Construct_Moved(fresh, (OwnedPtr *)self->first, pos);
        Construct_Repeated(gap, n, value);
        Construct_Moved(gap + n, pos, (OwnedPtr *)self->last);

        OwnedPtr *stop = (OwnedPtr *)self->last;
        for (OwnedPtr *old = (OwnedPtr *)self->first; old != stop; old++)
            CALL(ThreadTable_FreeSlot, old);
        CALL(Mem_Free, self->first);

        self->end = (uint8_t *)(fresh + total);
        OwnedPtr *old_first = (OwnedPtr *)self->first;
        if (old_first == NULL) {
            self->first = (uint8_t *)fresh;
            self->last = (uint8_t *)(fresh + n);
            return;
        }
        int32_t new_size = (int32_t)((OwnedPtr *)self->last - old_first) + (int32_t)n;
        self->first = (uint8_t *)fresh;
        self->last = (uint8_t *)(fresh + new_size);
        return;
    }
    if ((uint32_t)(last - pos) < n) {
        /* the copies reach past the end */
        Construct_Moved(pos + n, pos, last);
        OwnedPtr *end = (OwnedPtr *)self->last;
        Construct_Repeated(end, n - (uint32_t)(end - pos), value);
        OwnedPtr *stop = (OwnedPtr *)self->last;
        for (OwnedPtr *place = pos; place != stop; place++)
            CALL(AutoPtr_TakeBytes, place, value);
    } else {
        if (n == 0)
            return;
        Construct_Moved(last, last - n, last);
        OwnedPtr *to = (OwnedPtr *)self->last;
        OwnedPtr *from = to - n;
        while (from != pos) {
            from--;
            to--;
            CALL(AutoPtr_TakeBytes, to, from);
        }
        OwnedPtr *stop = pos + n;
        for (OwnedPtr *place = pos; place != stop; place++)
            Assign(place, value);
    }
    self->last += n * sizeof(OwnedPtr);
}
