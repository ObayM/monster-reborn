#include "../decomp.h"

/* allocates a 0xa8-byte object, constructs it and sets its vtable; returns NULL if allocation fails */
GAME_FN(0x415af0, CDECLCALL, uint32_t, BustUpResult_New, (void)) {
    uint32_t p = CALL(Mem_Alloc, 0xa8);
    uint32_t r = 0;
    if (p != 0) {
        CALL(BustUpResult_Construct, p);
        FIELD(uint32_t, p, 0) = ADDR(BustUpResult_Vtable);
        r = p;
    }
    return r;
}
