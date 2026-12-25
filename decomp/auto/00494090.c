#include "../decomp.h"

/* calls a registration routine passing a callback address */
GAME_FN(0x494090, CDECLCALL, uint32_t, PumpTasks_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_PumpTasks_StaticDestruct);
}
