#include "../decomp.h"

/* first step stores the tutorial dialog's wait time from the event; afterwards the command ends once it ran out */
GAME_FN(0x40bf60, CDECLCALL, void, Command_TutorialTimer, (void)) {
    uint32_t state = Command_State;
    if ((state & 0x7f) == 0) {
        uint32_t wait = Event_Arg2 << 16;
        Command_State = state + 1;
        wait += Event_Arg1;
        FIELD(uint32_t, FIELD(uint32_t, DuelField_Instance, 0x133c), 0x1c) = wait;
        return;
    }
    uint32_t dialog = FIELD(uint32_t, FIELD(uint32_t, DuelField_Instance, 0x133c), 0x1c);
    if (dialog == 0)
        Command_State = state & ~0x4000u;
}
