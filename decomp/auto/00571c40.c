#include "../cards.h"

GAME_FN(0x571c40, CDECLCALL, uint32_t, Command_RemoveLinks, (void))
{
    uint32_t args = ARG(3);
    uint32_t kind = args & 0xff;
    CALL_CDECL(kind == LINK_MARK || kind - 1 > 7 ? AT_Place_RemoveMarksFrom : AT_Place_RemoveLinksFrom, ARG(2), ARG(1), args >> 8 == 0);
    return END_COMMAND();
}
