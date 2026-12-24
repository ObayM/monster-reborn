#include "../decomp.h"

/* Calls a virtual predicate on arg1, then forwards all arguments to one of two virtual methods on this. */
GAME_FN(0x498010, THISCALL, uint32_t, sub_498010,
        (uint32_t self, uint32_t arg1, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6)) {
    uint32_t result;
    uint32_t vtbl;

    result = CALL_THIS(*(uint32_t *)(*(uint32_t *)arg1 + 0x40), arg1);
    vtbl = *(uint32_t *)self;

    if ((result & 0xff) == 0) {
        return CALL_THIS(*(uint32_t *)(vtbl + 0x04), self,
                         arg1, arg2, arg3, arg4, arg5, arg6);
    }
    return CALL_THIS(*(uint32_t *)(vtbl + 0x38), self,
                     arg1, arg2, arg3, arg4, arg5, arg6);
}
