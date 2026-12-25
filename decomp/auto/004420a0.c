#include "../decomp.h"

/* computes a grid position into a stack buffer, then forwards both offset pointers through the grid manager */
GAME_FN(0x4420a0, THISCALL, uint32_t, TypeDialog_ShowPointer, (uint32_t self)) {
    uint32_t *out = (uint32_t *)((uint8_t *)guest_frame() + 0x0);
    uint8_t *p = (uint8_t *)CALL(TypeDialog_GetCellPos, self, (uint32_t)out, 0);
    uint32_t a = *(uint32_t *)(p + 0) + 0x10;
    uint32_t b = *(uint32_t *)(p + 4) + 0x10;
    return CALL(PointerGlide_Start, Pointer_Object, a, b);
}
