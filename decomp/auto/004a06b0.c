#include "../decomp.h"

/* clears/gates an object then calls its vtable entry 6 with argument 1 */
GAME_FN(0x4a06b0, THISCALL, void, OwnedPtr_DeletePicture, (uint8_t *self)) {
    if (self[0] != 0) {
        uint8_t *obj = FIELD(uint8_t *, self, 4);
        if (obj != NULL) {
            uint32_t *vtbl = *(uint32_t **)obj;
            CALL_THIS(vtbl[6], obj, 1);
        }
    }
}
