#include "../decomp.h"

/* prints the message, raises SIGABRT and exits */
GAME_FN(0x5ccdfc, CDECLCALL, void, Abort_5ccdfc, (void))
{
    CALL_CDECL(0x5ccc59, 0xa);
    CALL_CDECL(0x5ce6b8, 0x16);
    CALL_CDECL(0x5c7042, 3);
}
