#include "../decomp.h"

GAME_FN(0x413b80, CDECLCALL, uint32_t, AttackDisplay_IsPlaying, (void)) {
    uint32_t obj = (uint32_t)AttackDisplay_Instance;
    uint32_t vtable = *(uint32_t *)obj;
    uint32_t result = CALL_THIS(*(uint32_t *)(vtable + 4), (void *)obj);
    return result & 0xff;
}
