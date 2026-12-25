#include "../types/std.h"

/* one {owned flag, pointer} entry of the vector, passed and stored by value */
typedef struct OwnedRef {
    uint8_t flag;           /* 0x00 */
    void *pointer;          /* 0x04 */
} OwnedRef;
_Static_assert(sizeof(OwnedRef) == 8 && offsetof(OwnedRef, pointer) == 4, "OwnedRef");

/* Appends a flag and pointer pair that now owns the pointer. */
GAME_FN(0x45b990, THISCALL, void, Vector_PushOwned, (Vector *self, uint32_t flag, uint32_t arg)) {
    OwnedRef *pair = STACK_ARGS(OwnedRef, 0);
    CALL(Vector_InsertOwned, self, self->last, 1, pair);
    if (pair->flag != 0) {
        CALL(Mem_Free, pair->pointer);
    }
}
