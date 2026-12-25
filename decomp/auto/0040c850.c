#include "../decomp.h"

typedef struct VSRef VSRef;
struct VSRef {
    void **vtbl;    /* 0x00 */
    uint32_t obj;   /* 0x04 */
    VSRef *next;    /* 0x08 */
    VSRef *prev;    /* 0x0c */
};
_Static_assert(offsetof(VSRef, obj) == 4 && offsetof(VSRef, next) == 8 && offsetof(VSRef, prev) == 0xc, "VSRef");

/* copy-construct range of 16-byte elements from [first,last) to dest, returns end of dest */
GAME_FN(0x40c850, STDCALL, VSRef *, Vector_CopyEffectRefs, (VSRef *first, VSRef *last, VSRef *dest)) {
    if (first == last) {
        return dest;
    }
    while (first != last) {
        CALL(SharedRef_CopyEffect, dest, first);
        first++;
        dest++;
    }
    return dest;
}
