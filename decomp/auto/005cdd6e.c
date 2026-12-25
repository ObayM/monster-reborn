#include "../decomp.h"

/* the C runtime's _fcloseall: closes every file but stdin, stdout and stderr, returns how many */
GAME_FN(0x5cdd6e, CDECLCALL, int, FcloseAll_5cdd6e, (void)) {
#define FILES GAME_VAR(uint32_t *, 0xa586c4)
    int closed = 0;
    CALL(CrtLock_5c646e, 2);
    for (int i = 3; i < GAME_VAR(int, 0xa596e0); i++) {
        uint32_t file = FILES[i];
        if (file == 0) continue;
        if (FIELD(uint8_t, file, 0xc) & 0x83 && CALL(fclose_5c52ba, file) != 0xffffffff) closed++;
        if (i >= 20) {
            CALL_STD(GAME_VAR(uint32_t, 0x5da200), FILES[i] + 0x20);
            CALL(CrtFree_5c50aa, FILES[i]);
            FILES[i] = 0;
        }
    }
    CALL(LeaveCriticalSectionByIndex_5c64cf, 2);
    return closed;
}
