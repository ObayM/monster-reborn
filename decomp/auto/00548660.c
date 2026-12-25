#include "../decomp.h"

/* tears down the object referenced at 0x22c: calls vtable[0x20] then vtable[8], then clears flags */
GAME_FN(0x548660, THISCALL, uint32_t, DirectPad_Release, (void *self)) {
    void *obj = FIELD(void *, self, 0x22c);
    if (obj != NULL) {
        uint32_t fn = *(uint32_t *)(*(uint32_t *)obj + 0x20);
        CALL_STD(fn, obj);
        obj = FIELD(void *, self, 0x22c);
        if (obj != NULL) {
            uint32_t fn2 = *(uint32_t *)(*(uint32_t *)obj + 0x8);
            CALL_STD(fn2, obj);
            FIELD(void *, self, 0x22c) = NULL;
        }
    }
    FIELD(uint8_t, self, 0x20c) = 0;
    FIELD(uint8_t, self, 0x4a0) = 0;
    FIELD(void *, self, 0x22c) = NULL;
    return 0;
}
