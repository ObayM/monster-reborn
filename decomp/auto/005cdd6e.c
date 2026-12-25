#include "../decomp.h"

/* the C runtime's _fcloseall: closes every file but stdin, stdout and stderr, returns how many */
GAME_FN(0x5cdd6e, CDECLCALL, int, CRT_FcloseAll, (void)) {
#define FILES GAME_VAR(uint32_t *, ADDR(Stdio_Streams))
    int closed = 0;
    CALL(Crt_Lock, 2);
    for (int i = 3; i < GAME_VAR(int, ADDR(Stdio_StreamCount)); i++) {
        uint32_t file = FILES[i];
        if (file == 0) continue;
        if (FIELD(uint8_t, file, 0xc) & 0x83 && CALL(Crt_FClose, file) != 0xffffffff) closed++;
        if (i >= 20) {
            WIN32(DeleteCriticalSection, FILES[i] + 0x20);
            CALL(Crt_Free, FILES[i]);
            FILES[i] = 0;
        }
    }
    CALL(Crt_Unlock, 2);
    return closed;
}
