#include "../decomp.h"

/* clears/invokes an owned object: if enabled and the pointer is non-null, calls its virtual method at vtable+0x8 with 1 */
GAME_FN(0x491670, THISCALL, void, AudioReaderPtr_Destruct, (uint8_t *self)) {
    if (self[0] != 0) {
        uint32_t *p = *(uint32_t **)(self + 4);
        if (p != NULL) {
            uint32_t *vt = (uint32_t *)*p;
            CALL_THIS(vt[2], p, 1);
        }
    }
}
