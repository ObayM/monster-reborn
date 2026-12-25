#include "../types/std.h"

/* SharedRef::operator=, written out in place */
static void AssignRef(SharedRef *self, SharedRef *other)
{
    if (self == other)
        return;
    VCALL(self, 4);
    if (other->next) {
        self->next = other;
        self->prev = other->prev;
        other->prev->next = self;
        other->prev = self;
    }
    self->obj = other->obj;
}

/* vector<SharedRef-like, 16 bytes>::insert(pos, n, value) fill-insert */
GAME_FN(0x478170, THISCALL, void, Vector_InsertBadgeRefs, (Vector *self, SharedRef *pos, uint32_t count, SharedRef *value)) {
    SharedRef *last = (SharedRef *)self->last;

    if ((uint32_t)((SharedRef *)self->end - last) >= count) {
        if ((uint32_t)(last - pos) >= count) {
            if (count == 0)
                return;
            SharedRef *source = last - count;
            SharedRef *out = last;
            while (source != last)
                CALL(SharedRef_CopyBadge, out++, source++);

            out = (SharedRef *)self->last;
            source = out - count;
            while (pos != source)
                AssignRef(--out, --source);

            for (SharedRef *item = pos; item != pos + count; item++)
                AssignRef(item, value);
            self->last = (uint8_t *)((SharedRef *)self->last + count);
        } else {
            SharedRef *out = pos + count;
            for (SharedRef *item = pos; item != last; item++)
                CALL(SharedRef_CopyBadge, out++, item);

            SharedRef *end = (SharedRef *)self->last;
            for (uint32_t left = count - (uint32_t)(end - pos); left != 0; left--)
                CALL(SharedRef_CopyBadge, end++, value);

            end = (SharedRef *)self->last;
            for (SharedRef *item = pos; item != end; item++)
                CALL(SharedRef_Assign, item, value);
            self->last = (uint8_t *)((SharedRef *)self->last + count);
        }
        return;
    }

    uint32_t grow = count;
    if (self->first) {
        uint32_t size = last - (SharedRef *)self->first;
        if (count < size)
            grow = size;
    }
    int32_t old_size = self->first ? (int32_t)(last - (SharedRef *)self->first) : 0;
    int32_t room = grow + old_size;
    SharedRef *grown = (SharedRef *)CALL(Mem_Alloc, (uint32_t)(room < 0 ? 0 : room) * sizeof(SharedRef));

    SharedRef *out = grown;
    for (SharedRef *item = (SharedRef *)self->first; item != pos; item++)
        CALL(SharedRef_CopyBadge, out++, item);

    SharedRef *fill = out;
    for (uint32_t left = count; left != 0; left--)
        CALL(SharedRef_CopyBadge, fill++, value);
    out += count;

    SharedRef *end = (SharedRef *)self->last;
    for (SharedRef *item = pos; item != end; item++)
        CALL(SharedRef_CopyBadge, out++, item);

    end = (SharedRef *)self->last;
    for (SharedRef *item = (SharedRef *)self->first; item != end; item++)
        VCALL(item, 0, 0);
    CALL(Mem_Free, FIELD(uint32_t, self, 4));

    SharedRef *first = (SharedRef *)self->first;
    self->end = (uint8_t *)(grown + room);
    if (first) {
        uint32_t size = (SharedRef *)self->last - first;
        self->first = (uint8_t *)grown;
        self->last = (uint8_t *)grown + ((size + count) << 4);
        return;
    }
    self->first = (uint8_t *)grown;
    self->last = (uint8_t *)(grown + count);
}
