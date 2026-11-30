#include "../decomp.h"

/* tries to create an object from the argument; stores it at this[-0xc] and its vtable[7] result at this[-0x10] if the result's first short is 1 */
GAME_FN(0x4921a0, THISCALL, uint32_t, sub_4921a0_4921a0, (uint8_t *self, uint32_t arg)) {
    uint32_t *obj = (uint32_t *)CALL_CDECL(0x4924e0, arg);
    if (obj == NULL) {
        return 0;
    }
    uint32_t res = CALL_THIS(((uint32_t *)obj[0])[7], obj);
    FIELD(uint32_t, self, -0x10) = res;
    if (res == 0) {
        CALL_THIS(((uint32_t *)obj[0])[2], obj, 1);
        return 0;
    }
    if (*(uint16_t *)res != 1) {
        CALL_THIS(((uint32_t *)obj[0])[2], obj, 1);
        return res & ~0xffu;
    }
    FIELD(uint32_t, self, -0xc) = (uint32_t)obj;
    return (res & ~0xffu) | 1;
}
