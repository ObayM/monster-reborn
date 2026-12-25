#include "../decomp.h"

/* prints the message, raises SIGABRT and exits */
GAME_FN(0x5ccdfc, CDECLCALL, void, Abort_5ccdfc, (void))
{
    CALL(Runtime_ErrorReport, 0xa);
    CALL(raise_5ce6b8, 0x16);
    CALL(quick_exit, 3);
}
