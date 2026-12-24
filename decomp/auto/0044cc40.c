#include "../decomp.h"

/* destructor: sets vtable at +0x14, drops a static refcount and deletes the shared object when it hits zero, then calls the base destructor */
GAME_FN(0x44cc40, THISCALL, uint32_t, sub_44cc40, (uint32_t self)) {
    FIELD(uint32_t, self, 0x14) = 0x5da720;
    GAME_VAR(int32_t, 0x5f33e8) = GAME_VAR(int32_t, 0x5f33e8) - 1;
    if (GAME_VAR(int32_t, 0x5f33e8) == 0) {
        uint32_t obj = GAME_VAR(uint32_t, 0x5f33ec);
        if (obj != 0) {
            uint32_t vt = FIELD(uint32_t, obj, 0);
            CALL_THIS(FIELD(uint32_t, vt, 0x34), obj, 1);
            GAME_VAR(uint32_t, 0x5f33ec) = 0;
        }
    }
    return CALL_THIS(0x45cfe0, self);
}
