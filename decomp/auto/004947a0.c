#include "../types/std.h"

/* inserts the value through Vector_InsertOwned's (owned, value) pair, then frees it if it stayed owned */
GAME_FN(0x4947a0, THISCALL, void, ThreadTable_PushEntry, (Vector *self, uint32_t arg)) {
    struct { uint8_t owned; uint8_t pad[3]; uint32_t value; } loc;
    loc.owned = (arg != 0);
    loc.value = arg;
    CALL(Vector_InsertOwned, self, self->last, 1, (uint32_t)&loc);
    if (loc.owned != 0) {
        CALL(Mem_Free, loc.value);
    }
}
