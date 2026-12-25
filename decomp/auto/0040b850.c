#include "../cards.h"
#include "../types/std.h"

/* the tutorial's spotlight: on the first step it shows a rectangle or a circle taken from the event's arguments */
GAME_FN(0x40b850, CDECLCALL, void, Command_TutorialFrame, (void)) {
    if (STEP) {
        void *dialog = FIELD(void *, DuelField_Instance, 0x133c);
        if ((VCALL(dialog, 4) & 0xff) == 0)
            END_COMMAND();
        return;
    }
    NEXT_STEP();

    uint32_t current = Event_Current;
    uint32_t args = Event_Arg2;
    uint8_t *spotlight = FIELD(uint8_t *, DuelField_Instance, 0x133c) + 0x224;
    uint8_t *frame = (uint8_t *)guest_frame();

    if (current & 0x8000) {
        int32_t arg1 = (int32_t)((current >> 16) & 0xffff);
        int32_t arg2 = (int32_t)(args & 0xffff);
        int32_t arg3 = (int32_t)((args >> 16) & 0xffff);
        int32_t arg1_tens = arg1 / 10;
        int32_t arg1_ones = arg1 % 10;
        int32_t arg2_hundreds = arg2 / 100;
        int32_t arg2_low = arg2 % 100;
        int32_t arg3_thousands = arg3 / 1000;
        int32_t arg3_low = arg3 % 1000;
        int32_t x = arg3_thousands + 10 * arg2_low;
        int32_t y = arg2_hundreds + 100 * arg1_ones;
        int32_t left = (x - arg1_tens) / 2;
        int32_t right = arg1_tens + left;
        int32_t top = (arg3_low - y) / 2;
        int32_t bottom = y + top;
        *(uint32_t *)(frame + 0x0) = (uint32_t)left;
        *(uint32_t *)(frame + 0x8) = (uint32_t)right;
        *(uint32_t *)(frame + 0x4) = (uint32_t)top;
        *(uint32_t *)(frame + 0xc) = (uint32_t)bottom;
        CALL(Spotlight_ShowRect, spotlight, frame + 0x8, frame + 0x0);
    } else {
        uint32_t x = (current >> 16) & 0xffff;
        uint32_t y = args & 0xffff;
        uint32_t radius = (args >> 16) & 0xffff;
        *(uint32_t *)(frame + 0xc) = y;
        *(uint32_t *)(frame + 0x8) = x;
        CALL(Spotlight_ShowCircle, spotlight, frame + 0x8, radius);
    }
}
