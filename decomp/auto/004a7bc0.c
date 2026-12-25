#include "../types/std.h"

/* Copies the refs from first up to end into the memory at to, returns one past the last one written */
GAME_FN(0x4a7bc0, STDCALL, uint32_t, Vector_CopyRectRefs, (uint32_t first, uint32_t end, uint32_t to)) {
    if (first == end)
        return to;

    uint32_t out = to;
    do {
        if (out != 0) {
            SharedRef *ref = (SharedRef *)out;
            SharedRef *source = (SharedRef *)first;
            ref->vtbl = source->vtbl;
            ref->obj = source->obj;
            ref->next = source->next;
            ref->prev = source->prev;
        }
        first += sizeof(SharedRef);
        out += sizeof(SharedRef);
    } while (first != end);
    return out;
}
