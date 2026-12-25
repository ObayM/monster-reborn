#include "../decomp.h"

/* prints the message, raises SIGABRT and exits */
GAME_FN(0x5ccdfc, CDECLCALL, void, Crt_Abort, (void)) {
    CALL(Runtime_ErrorReport, 0xa);
    CALL(Signal_Raise, 0x16);
    CALL(Crt_QuickExit, 3);
}
