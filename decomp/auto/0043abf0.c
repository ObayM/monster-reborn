#include "../decomp.h"

/* moves the real mouse pointer over the card slot the list has open */
GAME_FN(0x43abf0, THISCALL, uint32_t, DuelList_PointAtSlot, (uint32_t self, uint32_t slot)) {
    /* DuelList_GetSlotPos writes its x,y pair into the caller's own frame and hands the pointer back */
    uint32_t pointer = Pointer_Object;
    uint32_t pos = (uint32_t)((uint8_t *)guest_frame() + 4);
    uint32_t pair = CALL(DuelList_GetSlotPos, self, pos, slot);
    uint32_t arg2 = ((uint32_t *)pair)[1];
    uint32_t arg1 = ((uint32_t *)pair)[0];
    return CALL(PointerGlide_Start, pointer, arg1, arg2);
}
