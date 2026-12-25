#include "../cards.h"
#include "../types/std.h"

/* starts the tutorial's bust-up animation on the side the event names, then waits for it to finish */
GAME_FN(0x40b610, CDECLCALL, uint32_t, Command_TutorialBustUp, (void)) {
    if (STEP != 0) {
        uint8_t *bust = FIELD(uint8_t *, DuelField_Instance, 0x133c);
        uint32_t running = VCALL(bust, 0x4);
        if ((running & 0xff) != 0) return running;
        END_COMMAND();
        return Command_State;
    }

    NEXT_STEP();
    uint8_t *bust = FIELD(uint8_t *, DuelField_Instance, 0x133c);
    return CALL(TutorialBustUp_SetSide, bust + 0xac, ARG(1));
}
