#include "../decomp.h"

/* validates an embedded object and destroys the owner via vtable slot 0 on failure */
GAME_FN(0x488830, THISCALL, uint32_t, Widget_Validate_488830, (uint8_t *self, uint32_t unused)) {
    uint32_t *sub = (uint32_t *)(self + 0x10);
    uint32_t r = CALL_THIS(*(uint32_t *)(*sub + 0x1c), sub);
    if ((uint8_t)r == 0) {
        uint32_t obj = *(uint32_t *)(self + 4);
        uint32_t vtbl = *(uint32_t *)obj;
        return CALL_THIS(*(uint32_t *)vtbl, obj, 2);
    }
    return r;
}
