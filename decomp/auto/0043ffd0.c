#include "../types/std.h"

/* destroys every 16-byte element in a vector (calling vtable[0](0) on each), frees the buffer and clears begin/end/cap */
GAME_FN(0x43ffd0, THISCALL, void, Vector_DestroyAll, (Vector *vec)) {
    SharedRef *item = (SharedRef *)vec->first;
    SharedRef *end = (SharedRef *)vec->last;
    while (item != end) {
        CALL_THIS(*(uint32_t *)*(uint32_t *)item, item, 0);
        item++;
    }
    CALL(Mem_Free, vec->first);
    vec->first = NULL;
    vec->last = NULL;
    vec->end = NULL;
}
