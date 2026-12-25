#include "../decomp.h"

/* CRT-style loop over all open streams: flush/commit; mode 1 returns count of flushed, mode 0 returns -1 on error */
GAME_FN(0x5cb0dd, CDECLCALL, int32_t, Crt_FlushAllStreams, (int32_t mode)) {
    int32_t count = 0;
    int32_t err = 0;
    int32_t i;
    CALL(Crt_Lock, 2);
    for (i = 0; i < Stdio_StreamCount; i++) {
        uint32_t s = GAME_VAR(uint32_t *, ADDR(Stdio_Streams))[i];
        if (s != 0 && (FIELD(uint8_t, s, 0xc) & 0x83) != 0) {
            CALL(Crt_LockEntry, i, s);
            s = GAME_VAR(uint32_t *, ADDR(Stdio_Streams))[i];
            uint32_t flags = FIELD(uint32_t, s, 0xc);
            if ((flags & 0x83) != 0) {
                if (mode == 1) {
                    if ((int32_t)CALL(Crt_FlushCommit, s) != -1) {
                        count++;
                    }
                } else if (mode == 0) {
                    if ((flags & 2) != 0) {
                        if ((int32_t)CALL(Crt_FlushCommit, s) == -1) {
                            err |= -1;
                        }
                    }
                }
            }
            CALL(Crt_UnlockEntry, i, GAME_VAR(uint32_t *, ADDR(Stdio_Streams))[i]);
        }
    }
    CALL(Crt_Unlock, 2);
    if (mode == 1) {
        return count;
    }
    return err;
}
