#include "../decomp.h"

/* resolves an adjusted object and invokes a stdcall virtual method with an in/out slot; returns -1 or -2 on failure */
GAME_FN(0x490c30, THISCALL, uint32_t, sub_490c30, (uint32_t self)) {
    uint32_t adjusted = self - *(uint32_t *)(self - 4);
    uint32_t obj = *(uint32_t *)(adjusted - 0x18);
    if (obj == 0) {
        return 0xffffffffu;
    }

    uint32_t slot = adjusted;
    uint32_t vtable = *(uint32_t *)obj;
    uint32_t result = CALL_STD(*(uint32_t *)(vtable + 0x20), obj, &slot);
    if (result != 0) {
        return 0xfffffffeu;
    }
    return slot;
}
