#include "../decomp.h"

/* one-time initialization guard for the global object at PumpTasks_List */
GAME_FN(0x4940a0, CDECLCALL, void, PumpTasks_StaticDestruct, (void)) {
    uint8_t flag = PumpTasks_ExitGuard;
    if ((flag & 1) == 0) {
        PumpTasks_ExitGuard = (uint8_t)(flag | 1);
        CALL(Vector_Free, (void *)0x5f3490);
    }
}
