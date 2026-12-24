#include "../decomp.h"

/* destructs an object, freeing its critical section and owned sub-objects */
GAME_FN(0x4010f0, THISCALL, void, Object_Destruct_4010f0, (uint8_t *self)) {
    uint32_t p;
    uint32_t q;
    uint32_t obj;
    uint32_t vtbl;

    FIELD(uint32_t, self, 0) = 0x5da350;
    CALL_THIS(0x401b10, self);
    CALL_STD(GAME_VAR(uint32_t, 0x5da200), (uint32_t)(self + 8));

    p = FIELD(uint32_t, self, 0x254);
    if (p != 0) {
        q = FIELD(uint32_t, (uint32_t *)p, 0x30);
        if (q != 0) {
            CALL_CDECL(0x54a2d0, q);
            p = FIELD(uint32_t, self, 0x254);
            FIELD(uint32_t, (uint32_t *)p, 0x30) = 0;
        }
        p = FIELD(uint32_t, self, 0x254);
        if (p != 0) {
            CALL_CDECL(0x54a2d0, p);
            FIELD(uint32_t, self, 0x254) = 0;
        }
    }

    obj = FIELD(uint32_t, self, 0x258);
    if (obj != 0) {
        vtbl = FIELD(uint32_t, (uint32_t *)obj, 0);
        CALL_STD(FIELD(uint32_t, (uint32_t *)vtbl, 8), obj);
        FIELD(uint32_t, self, 0x258) = 0;
    }

    obj = FIELD(uint32_t, self, 0x25c);
    if (obj != 0) {
        vtbl = FIELD(uint32_t, (uint32_t *)obj, 0);
        CALL_STD(FIELD(uint32_t, (uint32_t *)vtbl, 8), obj);
        FIELD(uint32_t, self, 0x25c) = 0;
    }
}
