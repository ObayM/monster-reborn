#include "../types/std.h"

/* std::vector<SharedRef>::insert: puts count copies of val before pos, moving nodes together with their ring links */

/* how many nodes there are from one to the other: the byte difference shifted right, sign kept */
static int32_t node_count(SharedRef *from, SharedRef *to) {
    uint32_t bytes = (uint32_t)to - (uint32_t)from;
    if (bytes & 0x80000000u)
        return (int32_t)((bytes >> 4) | 0xf0000000u);
    return (int32_t)(bytes >> 4);
}

/* copy constructs [from, stop) into the raw memory at to, gives back where that ends */
static SharedRef *construct_copies(SharedRef *to, SharedRef *from, SharedRef *stop) {
    for (; from != stop; from++, to++)
        CALL(SharedRef_ConstructCopy, to, from);
    return to;
}

/* node lets go of what it has and takes a share of other's object */
static void share(SharedRef *node, SharedRef *other) {
    if (node == other)
        return;
    VCALL(node, 4);
    if (other->next != 0) {
        node->next = other;
        node->prev = other->prev;
        other->prev->next = node;
        other->prev = node;
    }
    node->obj = other->obj;
}

/* there is room, and enough nodes after pos to take the place past the end */
static void insert_shifting(Vector *self, SharedRef *pos, uint32_t count, SharedRef *val) {
    /* the last count nodes move out to the end */
    SharedRef *old_last = (SharedRef *)self->last;
    construct_copies(old_last, old_last - count, old_last);

    /* everything else from pos on moves up */
    SharedRef *src = (SharedRef *)self->last - count;
    SharedRef *dst = (SharedRef *)self->last;
    while (src != pos) {
        src--;
        dst--;
        share(dst, src);
    }

    for (SharedRef *node = pos, *stop = pos + count; node != stop; node++)
        share(node, val);

    self->last = (uint8_t *)((SharedRef *)self->last + count);
}

/* there is room, but part of the new run goes past the end */
static void insert_past_end(Vector *self, SharedRef *pos, uint32_t count, SharedRef *val) {
    construct_copies(pos + count, pos, (SharedRef *)self->last);

    SharedRef *fill = (SharedRef *)self->last;
    for (uint32_t left = count - node_count(pos, fill); left != 0; left--)
        CALL(SharedRef_ConstructCopy, fill++, val);

    SharedRef *end = (SharedRef *)self->last;
    for (SharedRef *node = pos; node != end; node++)
        CALL(SharedRef_Assign, node, val);

    self->last = (uint8_t *)end + (count << 4);
}

/* not enough room: builds the whole thing again in a new buffer */
static void insert_growing(Vector *self, SharedRef *pos, uint32_t count, SharedRef *val) {
    SharedRef *last = (SharedRef *)self->last;
    SharedRef *first = (SharedRef *)self->first;
    uint32_t size = 0;
    if (first != 0)
        size = node_count(first, last);

    uint32_t capacity = ((first != 0 && count < size) ? size : count) + size;
    if ((int32_t)capacity < 0)
        capacity = 0;

    SharedRef *buffer = (SharedRef *)CALL(Mem_Alloc, capacity << 4);

    SharedRef *dst = construct_copies(buffer, first, pos);
    SharedRef *fill = dst;
    for (uint32_t left = count; left != 0; left--)
        CALL(SharedRef_ConstructCopy, fill++, val);
    construct_copies(dst + count, pos, (SharedRef *)self->last);

    SharedRef *node = (SharedRef *)self->first;
    SharedRef *old_end = (SharedRef *)self->last;
    for (; node != old_end; node++)
        VCALL(node, 0, 0);
    CALL(Mem_Free, first);

    self->end = (uint8_t *)(buffer + capacity);
    self->first = (uint8_t *)buffer;
    if (first != 0)
        self->last = (uint8_t *)(buffer + (node_count(first, (SharedRef *)self->last) + count));
    else
        self->last = (uint8_t *)(buffer + count);
}

GAME_FN(0x4a7f20, THISCALL, void, Vector_InsertSharedRefs,
        (Vector *self, SharedRef *pos, uint32_t count, SharedRef *val))
{
    SharedRef *last = (SharedRef *)self->last;

    if ((uint32_t)node_count(last, (SharedRef *)self->end) < count) {
        insert_growing(self, pos, count, val);
    } else if ((uint32_t)node_count(pos, last) >= count) {
        if (count != 0)
            insert_shifting(self, pos, count, val);
    } else {
        insert_past_end(self, pos, count, val);
    }
}
