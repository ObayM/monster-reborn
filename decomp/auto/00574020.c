#include "../cards.h"

GAME_FN(0x574020, CDECLCALL, uint32_t, Command_SetDuelFlag, (void))
{
    static const uint8_t flag_of_event[] = {
        DUEL_FLAG_NO_EQUIPS_TODAY, DUEL_FLAG_NO_FIELD_SPELLS_TODAY, DUEL_FLAG_NO_LASTING_TRAPS_TODAY,
        DUEL_FLAG_NO_LASTING_SPELLS_TODAY, DUEL_FLAG_NO_TRAPS, DUEL_FLAG_NO_SPELLS, DUEL_FLAG_NO_EQUIPS,
    };
    uint32_t which = EVENTS.current.number - EVENT_NO_EQUIPS_TODAY;
    if (which < 7) {
        uint32_t flag = 1u << flag_of_event[which];
        if (EVENTS.current.args[0]) DUEL.flags |= flag;
        else DUEL.flags &= ~flag;
    }
    return END_COMMAND();
}
