#include "../decomp.h"

/* Looks up the three cards the event names, stores their ids and ends the command */
GAME_FN(0x408210, CDECLCALL, uint32_t, Command_StoreCardIds, (void)) {
    Event_CardId0 = CALL(Card_FromKind, Event_Arg1) & 0xffffu;
    Event_CardId1 = CALL(Card_FromKind, GAME_VAR(uint16_t, ADDR(Event_Arg2))) & 0xffffu;
    Event_CardId2 = CALL(Card_FromKind, Event_Arg3) & 0xffffu;

    Command_State &= 0xffffbfffu;
    return Command_State;
}
