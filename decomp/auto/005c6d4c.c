#include "../decomp.h"

/* CRT per-thread data init: allocates TLS slot and the main thread's data block */
GAME_FN(0x5c6d4c, CDECLCALL, uint32_t, CrtInitThreadData_5c6d4c, (void)) {
    uint32_t p;
    CALL(InitCriticalSections_5c6445);
    GAME_VAR(uint32_t, 0x5f0fc0) = CALL_STD(GAME_VAR(uint32_t, 0x5da134));
    if (GAME_VAR(uint32_t, 0x5f0fc0) != 0xffffffff) {
        p = CALL(calloc_5c50f2, 1, 0x74);
        if (p != 0) {
            if (CALL_STD(GAME_VAR(uint32_t, 0x5da14c), GAME_VAR(uint32_t, 0x5f0fc0), p) != 0) {
                CALL(sub_5c6da0, p);
                uint32_t tid = CALL_STD(GAME_VAR(uint32_t, 0x5da18c));
                FIELD(uint32_t, p, 4) |= 0xffffffff;
                FIELD(uint32_t, p, 0) = tid;
                return 1;
            }
        }
    }
    return 0;
}
