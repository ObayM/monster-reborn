#include "../decomp.h"

/* destructor: resets vtable, decrements global refcount, deletes shared singleton when it reaches zero */
GAME_FN(0x413e90, THISCALL, void, sub_413e90, (uint32_t *self)) {
    *self = 0x5da720;
    GAME_VAR(int32_t, 0x5f33e8) = GAME_VAR(int32_t, 0x5f33e8) - 1;
    if (GAME_VAR(int32_t, 0x5f33e8) == 0) {
        uint32_t *obj = GAME_VAR(uint32_t *, 0x5f33ec);
        if (obj != NULL) {
            CALL_THIS(((uint32_t *)*obj)[0x34 / 4], obj, 1);
            GAME_VAR(uint32_t *, 0x5f33ec) = NULL;
        }
    }
}
