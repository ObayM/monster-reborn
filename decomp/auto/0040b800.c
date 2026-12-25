#include "../cards.h"
#include "../types/std.h"

/* the tutorial's text: on the first step it clears a byte of the dialog, then waits until the dialog is idle */
GAME_FN(0x40b800, CDECLCALL, void, Command_ClearTutorialText, (void)) {
    if (STEP == 0) {
        NEXT_STEP();
        void *dialog = FIELD(void *, DuelField_Instance, 0x133c);
        FIELD(uint8_t, dialog, 0x170) = 0;
        return;
    }
    void *dialog = FIELD(void *, DuelField_Instance, 0x133c);
    if ((VCALL(dialog, 4) & 0xff) == 0)
        END_COMMAND();
}
