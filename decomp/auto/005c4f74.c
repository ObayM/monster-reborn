#include "../decomp.h"

/* type_info destructor: back to the empty state, freeing the name under the CRT lock */
GAME_FN(0x5c4f74, THISCALL, uint32_t, TypeInfo_Destruct, (uint8_t *self)) {
    FIELD(uint32_t, self, 0) = ADDR(TypeInfo_Vtable);
    CALL(Crt_Lock, 0x1b);
    void *name = (void *)FIELD(uint32_t, self, 4);
    if (name) {
        CALL(Crt_Free, name);
    }
    return CALL(Crt_Unlock, 0x1b);
}
