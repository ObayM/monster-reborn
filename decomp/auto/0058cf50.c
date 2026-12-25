#include "../types/events.h"

/* Marks the attack as beaten and ends the battle */
GAME_FN(0x58cf50, CDECLCALL, uint16_t, Run_NegateAttack, (Effect *effect)) {
    if (effect->negated) return 0;

    CALL(Event_Post, effect->value & 0xff ? EVENT_OF(1, EVENT_MARK_ATTACKED) : EVENT_MARK_ATTACKED,
         effect->value >> 8 & 0xff, 1, 0);
    CALL(Event_Post, EVENT_OF(effect->player, EVENT_END_BATTLE), 0, 0, 0);
    return 0;
}
