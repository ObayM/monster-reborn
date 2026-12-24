#include "../decomp.h"

/* destructor: switches to class vtable, releases owned object, then restores base vtable */
GAME_FN(0x54b910, THISCALL, void, sub_54b910, (uint8_t *self)) {
    FIELD(uint32_t, self, 0x0) = 0x5dcad0;
    if (FIELD(uint8_t, self, 0x4) != 0) {
        uint32_t obj = FIELD(uint32_t, self, 0x8);
        if (obj != 0) {
            uint32_t vtbl = FIELD(uint32_t, (void *)obj, 0x0);
            uint32_t fn = FIELD(uint32_t, (void *)vtbl, 0x0);
            CALL_THIS(fn, (void *)obj, 1);
        }
    }
    FIELD(uint32_t, self, 0x0) = 0x5dc13c;
}
