#include "../decomp.h"

/* releases the sub-object, the two owned objects, and the two referenced objects */
GAME_FN(0x4011b0, THISCALL, void, sub_4011b0, (uint32_t *self)) {
    uint32_t obj = self[0];
    if (obj != 0) {
        uint32_t inner = *(uint32_t *)(obj + 0x30);
        if (inner != 0) {
            CALL_CDECL(0x54a2d0, inner);
            obj = self[0];
            *(uint32_t *)(obj + 0x30) = 0;
        }
        obj = self[0];
        if (obj != 0) {
            CALL_CDECL(0x54a2d0, obj);
            self[0] = 0;
        }
    }
    uint32_t p = self[1];
    if (p != 0) {
        uint32_t vtbl = *(uint32_t *)p;
        CALL_STD(*(uint32_t *)(vtbl + 8), p);
        self[1] = 0;
    }
    p = self[2];
    if (p != 0) {
        uint32_t vtbl = *(uint32_t *)p;
        CALL_STD(*(uint32_t *)(vtbl + 8), p);
        self[2] = 0;
    }
}
