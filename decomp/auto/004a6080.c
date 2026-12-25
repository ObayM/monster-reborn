#include "../decomp.h"

/* releases the COM interface pointer at offset 4 and sets it to NULL */
GAME_FN(0x4a6080, THISCALL, uint32_t, DirectDraw_Release, (void *self)) {
    void *iface = FIELD(void *, self, 4);
    if (iface) {
        uint32_t *vtbl = *(uint32_t **)iface;
        CALL_STD(vtbl[2], iface);
        FIELD(void *, self, 4) = NULL;
    }
    return 0;
}
