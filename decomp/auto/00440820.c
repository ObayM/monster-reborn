#include "../decomp.h"

static uint32_t GetVfunc(uint32_t obj, uint32_t off)
{
    uint32_t vtbl = *(uint32_t *)obj;
    return *(uint32_t *)(vtbl + off);
}

/* checks/marks one of two embedded subobjects at this+0xe8 based on virtual callbacks */
GAME_FN(0x440820, THISCALL, void, sub_440820, (uint32_t self_arg, uint32_t param_2_arg))
{
    uint32_t self = self_arg;
    uint32_t param_2 = param_2_arg;
    uint32_t frame = (uint32_t)guest_frame();
    uint32_t slot_this = frame + 0x8;
    uint32_t slot_arg = frame + 0x10;
    uint32_t i;

    *(uint32_t *)slot_this = self;
    *(uint32_t *)slot_arg = param_2;

    CALL_THIS(GetVfunc(param_2, 0x4), param_2, slot_this, slot_arg);

    if ((uint8_t)CALL_THIS(GetVfunc(self, 0x18), self) != 0) {
        for (i = 0; i < 2; i++) {
            uint32_t obj = self + 0xe8 + i * 0xb8;
            uint32_t a = *(uint32_t *)slot_this;
            uint32_t b = *(uint32_t *)slot_arg;

            if ((uint8_t)CALL_THIS(GetVfunc(obj, 0x14), obj, a, b) != 0) {
                GAME_VAR(uint32_t, Cursor_CardObject) = obj;
                CALL(SetFlag_4182d0);

                if ((uint8_t)CALL_THIS(GetVfunc(param_2, 0x2c), param_2) != 0 ||
                    (uint8_t)CALL(Keys_IsPressed, GAME_VAR(uint32_t, Keys_Object), 6) != 0) {
                    *(uint32_t *)(obj + 0x18) = 1;
                    *(uint32_t *)(obj + 0x1c) = 0x100;
                    *(uint8_t *)(self + 0x19) = 1;
                    *(uint32_t *)(self + 0x10) = i;
                    CALL_THIS(GetVfunc(param_2, 0x18), param_2);
                    CALL(Sound_PlayMenu, 1);
                }
            }
        }
    }
}
