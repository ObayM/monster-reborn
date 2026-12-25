#include "../decomp.h"

/* one-time destruction of the global task list */
GAME_FN(0x4940a0, CDECLCALL, void, PumpTasks_StaticDestruct, (void)) {
    if (!(PumpTasks_ExitGuard & 1)) {
        PumpTasks_ExitGuard |= 1;
        CALL(Vector_Free, &PumpTasks_List);
    }
}
