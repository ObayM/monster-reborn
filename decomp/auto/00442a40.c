#include "../decomp.h"

/* fetches an object pair and forwards their +0x10 members to the global manager */
GAME_FN(0x442a40, THISCALL, uint32_t, AttributeDialog_ShowPointer, (uint32_t self)) {
    uint32_t *out = (uint32_t *)((uint8_t *)guest_frame() + 0);
    uint32_t pair = CALL(AttributeDialog_GetSlotPos, self, (uint32_t)out, 0);
    uint32_t *p = (uint32_t *)pair;
    uint32_t a = p[0] + 0x10;
    uint32_t b = p[1] + 0x10;
    uint32_t manager = Pointer_Object;
    return CALL(PointerGlide_Start, manager, a, b);
}
