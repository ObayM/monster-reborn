#include "../cards.h"

/* waits until the cursor points at the card the tutorial asked for, then ends the command */
GAME_FN(0x40bad0, THISCALL, void, Command_WaitForCursor, (uint32_t entry_ecx)) {
    uint8_t *slot = (uint8_t *)guest_frame() + 0x10;
    *(uint32_t *)slot = entry_ecx;

    uint32_t player = (Event_Current & 0xffffu) >> 15;
    uint32_t place = Event_Arg2 & 0xffffu;
    uint32_t ask = Event_Arg1;
    uint32_t index = Event_Arg3;
    uint32_t self = Cursor_CardObject;

    if (self != 0) {
        uint16_t *found = (uint16_t *)CALL(CardView_GetSpot, self, slot);
        uint16_t val = *found;
        *(uint16_t *)slot = val;
        uint32_t spot = *(uint32_t *)slot & 0xffffu;

        if ((spot & 1u) != player) return;
        if ((spot >> 1 & 0x1fu) != place) return;
        if ((spot >> 6 & 0xffu) != index) return;

        CardView_HoverGlow = 1;
        if (ask != 0) {
            uint32_t pressed = (ask == 1) ? CALL(Input_HasConfirm) : CALL(Input_HasCancel);
            if (pressed == 0) return;
        }
        END_COMMAND();
        return;
    }

    if ((int32_t)place < 0x10) return;

    if (ask != 0) {
        uint32_t pressed = (ask == 1) ? CALL(Input_HasConfirm) : CALL(Input_HasCancel);
        if (pressed == 0) return;
    }
    END_COMMAND();
}
