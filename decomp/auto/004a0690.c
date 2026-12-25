#include "../decomp.h"

/* releases the object at offset 0x4 when the flag byte is set */
GAME_FN(0x4a0690, THISCALL, void, OwnedPtr_DeleteCanvas, (uint8_t *self)) {
    if (self[0] != 0) {
        void *obj = *(void **)(self + 4);
        if (obj != 0) {
            uint32_t *vtbl = *(uint32_t **)obj;
            CALL_THIS(vtbl[0x3a], obj, 1);
        }
    }
}
