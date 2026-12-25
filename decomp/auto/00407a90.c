#include "../cards.h"

/* marks the place held back as a tribute for the card now being played */
GAME_FN(0x407a90, CDECLCALL, void, Command_AddPlaceMark, (void)) {
    uint32_t player = (Event_Current & 0xffffu) >> 15;
    CALL(PlaceMarks_AddHeldTribute, player, Event_Arg1);
    END_COMMAND();
}
