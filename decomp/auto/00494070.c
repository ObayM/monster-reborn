#include "../decomp.h"

/* calls one initializer then tail-calls another */
GAME_FN(0x494070, CDECLCALL, uint32_t, PumpTasks_StaticInitList, (void)) {
    CALL(PumpTasks_ConstructList);
    return CALL(PumpTasks_RegisterExit);
}
