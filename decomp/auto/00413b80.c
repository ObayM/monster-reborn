#include "../decomp.h"

GAME_FN(0x413b80, CDECLCALL, uint32_t, sub_413b80_ADDR, (void)) {
    uint32_t obj = GAME_VAR(uint32_t, 0x5f2fc4);
    uint32_t vtable = *(uint32_t *)obj;
    uint32_t result = CALL_THIS(*(uint32_t *)(vtable + 4), (void *)obj);
    return result & 0xff;
}
