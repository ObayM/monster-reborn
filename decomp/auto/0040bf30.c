#include "../cards.h"

/* Shows the attacking card and waits for a target to be picked */
GAME_FN(0x40bf30, CDECLCALL, uint32_t, Command_PointAttack, (void)) {
    uint16_t attacker = Event_Arg1;
    CALL(AttackDisplay_SetAttacker, attacker);
    CALL(AttackDisplay_AwaitTarget);
    return END_COMMAND();
}
