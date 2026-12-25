#include "../types/std.h"

/* shows the event's card in the panel at the side of the duel screen */
GAME_FN(0x407120, CDECLCALL, uint32_t, Command_ShowCardInfo, (void)) {
    uint32_t id = CALL(Card_FromKind, Event_Arg1);
    void *panel = (void *)((uint32_t)DuelField_Instance + 0x3c);
    VCALL(panel, 0x24, id & 0xffff);
    Command_State &= ~0x4000;
    return Command_State;
}
