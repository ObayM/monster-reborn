#include "../decomp.h"

/* destructor that resets several vtable pointers and releases refcounted globals */
GAME_FN(0x43d200, THISCALL, uint32_t, Obj_Destructor_43d200, (uint8_t *self)) {
    uint32_t *obj;

    FIELD(uint32_t, self, 0x0) = 0x5dac94;
    GAME_VAR(uint32_t, 0x5f3020) = GAME_VAR(uint32_t, 0x5f3020) - 1;
    if (GAME_VAR(uint32_t, 0x5f3020) == 0) {
        obj = (uint32_t *)GAME_VAR(uint32_t, 0x5f3024);
        if (obj != 0) {
            CALL_THIS(((uint32_t *)obj[0])[0xd], obj, 1);
            GAME_VAR(uint32_t, 0x5f3024) = 0;
        }
    }

    FIELD(uint32_t, self, 0x0) = 0x5da868;
    GAME_VAR(uint32_t, 0x5f2fd0) = GAME_VAR(uint32_t, 0x5f2fd0) - 1;
    if (GAME_VAR(uint32_t, 0x5f2fd0) == 0) {
        obj = (uint32_t *)GAME_VAR(uint32_t, 0x5f2fd4);
        if (obj != 0) {
            CALL(Obj_Destroy_41eed0, obj);
            CALL(sub_54a2d0, obj);
            GAME_VAR(uint32_t, 0x5f2fd4) = 0;
        }

        obj = (uint32_t *)GAME_VAR(uint32_t, 0x5f2fd8);
        if (obj != 0) {
            CALL_THIS(((uint32_t *)obj[0])[0xd], obj, 1);
            GAME_VAR(uint32_t, 0x5f2fd8) = 0;
        }
    }

    FIELD(uint32_t, self, 0xac) = 0x5da720;
    GAME_VAR(uint32_t, 0x5f33e8) = GAME_VAR(uint32_t, 0x5f33e8) - 1;
    if (GAME_VAR(uint32_t, 0x5f33e8) == 0) {
        obj = (uint32_t *)GAME_VAR(uint32_t, 0x5f33ec);
        if (obj != 0) {
            CALL_THIS(((uint32_t *)obj[0])[0xd], obj, 1);
            GAME_VAR(uint32_t, 0x5f33ec) = 0;
        }
    }

    CALL(Obj_Destroy_41eed0, self + 0x54);
    return CALL(sub_45cfe0, self);
}
