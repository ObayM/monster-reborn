#include "../types/crt_file.h"

/* CRT-style loop over all open streams: flush/commit; mode 1 returns count of flushed, mode 0 returns -1 on error */
GAME_FN(0x5cb0dd, CDECLCALL, int32_t, Crt_FlushAllStreams, (int32_t mode)) {
    int32_t count = 0;
    int32_t err = 0;
    CALL(Crt_Lock, 2);
    for (int32_t i = 0; i < Stdio_StreamCount; i++) {
        CrtFile *file = (CrtFile *)GAME_VAR(uint32_t *, ADDR(Stdio_Streams))[i];
        if (file == NULL || (file->flags & 0x83) == 0)
            continue;
        CALL(Crt_LockEntry, i, file);
        file = (CrtFile *)GAME_VAR(uint32_t *, ADDR(Stdio_Streams))[i];
        uint32_t flags = file->flags;
        if ((flags & 0x83) != 0) {
            if (mode == 1) {
                if ((int32_t)CALL(Crt_FlushCommit, file) != -1)
                    count++;
            } else if (mode == 0 && (flags & CRT_FILE_WRITE) != 0) {
                if ((int32_t)CALL(Crt_FlushCommit, file) == -1)
                    err = -1;
            }
        }
        CALL(Crt_UnlockEntry, i, GAME_VAR(uint32_t *, ADDR(Stdio_Streams))[i]);
    }
    CALL(Crt_Unlock, 2);
    if (mode == 1)
        return count;
    return err;
}
