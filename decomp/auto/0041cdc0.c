#include "../types/std.h"

/* One entry: a user count in front of the object it points to. */
typedef struct OwnedEntry {
    uint8_t users;
    uint32_t obj;
} OwnedEntry;

/* Deletes the objects and empties the vector but keeps its buffer. */
GAME_FN(0x41cdc0, THISCALL, void, OwnVec_DeleteAll, (Vector *self)) {
    OwnedEntry *begin = (OwnedEntry *)self->first;
    OwnedEntry *end = (OwnedEntry *)self->last;
    for (OwnedEntry *entry = begin; entry != end; entry++) {
        if (entry->users != 0) {
            uint32_t obj = entry->obj;
            if (obj != 0) {
                VCALL(obj, 0, 1);
            }
        }
    }
    self->last = (uint8_t *)begin;
}
