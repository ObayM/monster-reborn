#include "../types/dialogs.h"

/* glides the mouse pointer to the middle of the cell the dialog is pointing at */
GAME_FN(0x4420a0, THISCALL, uint32_t, TypeDialog_ShowPointer, (TypeDialog *self)) {
    uint32_t *out = (uint32_t *)guest_frame();
    uint32_t *pos = (uint32_t *)CALL(TypeDialog_GetCellPos, self, (uint32_t)out, 0);
    uint32_t x = pos[0] + 0x10;
    uint32_t y = pos[1] + 0x10;
    return CALL(PointerGlide_Start, Pointer_Object, x, y);
}
