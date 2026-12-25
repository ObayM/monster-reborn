#include "../decomp.h"

/* allocates a 0xa4-byte object, constructs it and sets its vtable; returns NULL if allocation fails */
GAME_FN(0x415130, CDECLCALL, uint32_t *, BustUpStart_New, (void)) {
    uint32_t *p = (uint32_t *)CALL(Mem_Alloc, 0xa4);
    uint32_t *r = (uint32_t *)0;
    if (p) {
        CALL(BustUpStart_Construct, p);
        *p = ADDR(BustUpStart_Vtable);
        r = p;
    }
    return r;
}
