#include "../decomp.h"

/* CRT heap init: creates the process heap and initializes it, destroying it on failure */
GAME_FN(0x5ca249, CDECLCALL, uint32_t, CrtHeapInit_5ca249, (int32_t param_1)) {
    uint32_t h = WIN32(HeapCreate, (uint32_t)(param_1 == 0), 0x1000, 0);
    GAME_VAR(uint32_t, 0xa596fc) = h;
    if (h != 0) {
        if (CALL(sub_5ca285) != 0) {
            return 1;
        }
        WIN32(HeapDestroy, GAME_VAR(uint32_t, 0xa596fc));
    }
    return 0;
}
