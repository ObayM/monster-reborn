#include "../cards.h"

/* Moves the replay to the wanted label, or back to its start if there is none */
GAME_FN(0x40bff0, CDECLCALL, uint32_t, Command_JumpToLabel, (void)) {
    uint16_t target = Event_Arg1;

    CALL(Replay_Rewind);
    while (!CALL(Replay_AtEnd)) {
        CALL(Replay_Advance);
        Event *event = (Event *)CALL(Replay_GetEvent);
        if (*(uint16_t *)event == EVENT_LABEL) {
            Event *label = (Event *)CALL(Replay_GetEvent);
            if (label->args[0] == target)
                return END_COMMAND();
        }
    }
    CALL(Replay_Rewind);
    return END_COMMAND();
}
