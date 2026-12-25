#include "../decomp.h"

/* allocates a 0xa8-byte object, constructs it and sets its vtable; returns NULL if allocation fails */
GAME_FN(0x415af0, CDECLCALL, uint32_t, sub_415af0, (void)) {
    uint32_t p = CALL(new_54a1d0, 0xa8);
    uint32_t r = 0;
    if (p != 0) {
        CALL(sub_415c90, p);
        FIELD(uint32_t, p, 0) = STR(0x5da820, "P[A");
        r = p;
    }
    return r;
}
