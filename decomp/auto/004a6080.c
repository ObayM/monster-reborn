#include "../decomp.h"

/* releases the COM interface pointer at offset 0x4 and sets it to NULL */
GAME_FN(0x4a6080, THISCALL, uint32_t, DirectDraw_Release, (void *self)) {
    void *obj = FIELD(void *, self, 4);
    if (obj) {
        uint32_t *vtbl = *(uint32_t **)obj;
        CALL_STD(vtbl[2], obj);
        FIELD(void *, self, 4) = NULL;
    }
    return 0;
}
