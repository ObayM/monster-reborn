#include "../cards.h"

/* Jumps to the event's label if the dialog was answered with the wanted value */
GAME_FN(0x40bfc0, CDECLCALL, uint32_t, Command_JumpIfAnswer, (void)) {
    if (Dialog_Answer == ARG(2))
        CALL(Command_JumpToLabel);
    return END_COMMAND();
}
