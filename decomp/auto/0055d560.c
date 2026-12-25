#include "../decomp.h"

/* if the flag byte is set and the owned object pointer is non-null, call its vtable[0] with arg 1 */
GAME_FN(0x55d560, THISCALL, void, OwnedPtr_Destruct, (char *self)) {
    if (*self != '\0') {
        uint32_t obj = *(uint32_t *)(self + 4);
        if (obj != 0) {
            uint32_t vtbl = *(uint32_t *)obj;
            CALL_THIS(*(uint32_t *)vtbl, obj, 1);
        }
    }
}
