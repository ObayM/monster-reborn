#include "../types/crt_file.h"

/* fseek with the stream lock held around the real work */
GAME_FN(0x5c5767, CDECLCALL, uint32_t, Crt_FSeek, (CrtFile *stream, int32_t offset, int32_t whence)) {
    CALL(CRT_LockFile, stream);
    uint32_t result = CALL(Crt_FSeekLocked, stream, offset, whence);
    CALL(CRT_UnlockFile, stream);
    return result;
}
