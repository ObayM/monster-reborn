#include "../decomp.h"

/* adjusts this, stores it in a stack slot passed to a virtual method, and returns the updated slot or -1/-2 */
GAME_FN(0x490c30, THISCALL, uint32_t, Music_GetFrequency, (uint32_t self)) {
    uint32_t adjusted = self - *(uint32_t *)(self - 4);
    uint32_t node, *slot = &node;

    *slot = adjusted;

    uint32_t obj = *(uint32_t *)(adjusted - 0x18);
    if (obj == 0) {
        return 0xffffffffu;
    }

    uint32_t vtable = *(uint32_t *)obj;
    uint32_t result = CALL_STD(*(uint32_t *)(vtable + 0x20), obj, slot);
    if (result != 0) {
        return 0xfffffffeu;
    }
    return *slot;
}
