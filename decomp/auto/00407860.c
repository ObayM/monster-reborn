#include "../cards.h"

/* has the attack display go back to waiting, then ends the command */
GAME_FN(0x407860, CDECLCALL, void, Command_ClearAttackDisplay, (void)) {
    CALL_CDECL(AT_AttackDisplay_ClearPick, (uint32_t)Event_Arg1);
    END_COMMAND();
}
