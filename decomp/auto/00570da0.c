#include "../cards.h"

GAME_FN(0x570da0, CDECLCALL, void, Command_MarkAttacked, (void)) {
    uint32_t player = PLAYER;
    CALL(Monster_MarkAttacked, player, Event_Arg1);
    END_COMMAND();
}
