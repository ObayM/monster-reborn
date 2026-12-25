#include "../decomp.h"

/* allocates a 0xa4-byte object, constructs it and sets its vtable; returns NULL if allocation fails */
GAME_FN(0x415130, CDECLCALL, uint32_t *, Object_New, (void)) {
    uint32_t *p = (uint32_t *)CALL(new_54a1d0, 0xa4);
    uint32_t *r = (uint32_t *)0;
    if (p) {
        CALL(sub_4152d0, p);
        *p = 0x5da800;
        r = p;
    }
    return r;
}
