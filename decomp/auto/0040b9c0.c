#include "../cards.h"
#include "../types/std.h"

/* hides the tutorial's spotlight: on the first step at once, otherwise once the dialog reports idle */
GAME_FN(0x40b9c0, CDECLCALL, uint32_t, Command_ClearTutorialFrame, (void)) {
    if (STEP == 0) {
        NEXT_STEP();
        return CALL_FAST(AT_Spotlight_Hide, FIELD(uint8_t *, DuelField_Instance, 0x133c) + 0x224, DuelField_Instance);
    }
    void *dialog = FIELD(void *, DuelField_Instance, 0x133c);
    uint32_t idle = VCALL(dialog, 4);
    if ((idle & 0xff) == 0) {
        END_COMMAND();
        return Command_State;
    }
    return idle;
}
