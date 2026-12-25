#include "../decomp.h"

/* the table of stream pointers, read fresh on every use */
static uint32_t *Stream_Table(void) { return (uint32_t *)(uintptr_t)Stdio_Streams; }

/* the C runtime's _fcloseall: closes every file but stdin, stdout and stderr, returns how many */
GAME_FN(0x5cdd6e, CDECLCALL, int, CRT_FcloseAll, (void)) {
    int closed = 0;
    CALL(Crt_Lock, 2);
    for (int i = 3; i < Stdio_StreamCount; i++) {
        uint32_t file = Stream_Table()[i];
        if (file == 0) continue;
        if (FIELD(uint8_t, file, 0xc) & 0x83 && CALL(Crt_FClose, file) != 0xffffffff)
            closed++;
        if (i >= 20) {
            WIN32(DeleteCriticalSection, Stream_Table()[i] + 0x20);
            CALL(Crt_Free, Stream_Table()[i]);
            Stream_Table()[i] = 0;
        }
    }
    CALL(Crt_Unlock, 2);
    return closed;
}
