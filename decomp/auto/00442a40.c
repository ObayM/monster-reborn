#include "../types/dialogs.h"

/* moves the real mouse pointer onto one of the icons */
GAME_FN(0x442a40, THISCALL, uint32_t, AttributeDialog_ShowPointer, (AttributeDialog *self)) {
    uint32_t *out = (uint32_t *)((uint8_t *)guest_frame() + 0);
    uint32_t *pos = (uint32_t *)CALL(AttributeDialog_GetSlotPos, self, out, 0);
    return CALL(PointerGlide_Start, Pointer_Object, pos[0] + 0x10, pos[1] + 0x10);
}
