#include "../decomp.h"

/* validates an encoded field against globals, updates a flag and clears bit 14 of a status word */
GAME_FN(0x40bad0, THISCALL, void, Command_WaitForCursor, (uint32_t entry_ecx)) {
    uint8_t *slot = (uint8_t *)guest_frame() + 0x10;
    *(uint32_t *)slot = entry_ecx;

    uint32_t bit = (Event_Current & 0xffffu) >> 15;
    uint32_t low = Event_Arg2 & 0xffffu;
    uint32_t hi0 = Event_Arg1;
    uint32_t hi1 = Event_Arg3;
    uint32_t self = Cursor_CardObject;

    if (self != 0) {
        uint32_t p = CALL(CardView_GetSpot, self, slot);
        uint16_t val = *(uint16_t *)p;
        *(uint16_t *)slot = val;
        uint32_t v = *(uint32_t *)slot & 0xffffu;

        if ((v & 1u) != bit) return;
        if (((v >> 1) & 0x1fu) != low) return;
        if (((v >> 6) & 0xffu) != hi1) return;

        CardView_HoverGlow = 1;
        if (hi0 != 0) {
            uint32_t r = (hi0 == 1) ? CALL(Input_HasConfirm) : CALL(Input_HasCancel);
            if (r == 0) return;
        }
        Command_State &= 0xffffbfffu;
        return;
    }

    if ((int32_t)low < 0x10) return;

    if (hi0 != 0) {
        uint32_t r = (hi0 == 1) ? CALL(Input_HasConfirm) : CALL(Input_HasCancel);
        if (r == 0) return;
    }
    Command_State &= 0xffffbfffu;
}
