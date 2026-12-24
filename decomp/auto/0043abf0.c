#include "../decomp.h"

/* builds a pair into a real stack slot via a helper and passes it to the global object's method */
GAME_FN(0x43abf0, THISCALL, uint32_t, sub_43abf0, (uint32_t self, uint32_t param_1)) {
    uint32_t obj = GAME_VAR(uint32_t, 0x5f33e4);
    uint32_t local_ptr = (uint32_t)((uint8_t *)guest_frame() + 4);
    uint32_t pair_ptr = CALL_THIS(0x43aba0, self, local_ptr, param_1);
    uint32_t arg2 = ((uint32_t *)pair_ptr)[1];
    uint32_t arg1 = ((uint32_t *)pair_ptr)[0];
    return CALL_THIS(0x47fcb0, obj, arg1, arg2);
}
