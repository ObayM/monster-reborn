#include "../decomp.h"

/* one {owned flag, pointer} entry of the vector, passed and stored by value */
typedef struct OwnedRef {
    uint8_t flag;           /* 0x00 */
    void *pointer;          /* 0x04 */
} OwnedRef;
_Static_assert(sizeof(OwnedRef) == 8 && offsetof(OwnedRef, pointer) == 4, "OwnedRef");

/* Releases the pointer of every owned entry in the range. */
GAME_FN(0x45bbd0, STDCALL, void, Vector_FreeOwnedRange, (OwnedRef *entry, OwnedRef *end)) {
    for (; entry != end; entry++) {
        if (entry->flag != 0) {
            CALL(Mem_Free, entry->pointer);
        }
    }
}
