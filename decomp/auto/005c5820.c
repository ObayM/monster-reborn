#include "../types/crt_file.h"

/* ftell with the stream lock held around the real work */
GAME_FN(0x5c5820, CDECLCALL, uint32_t, Crt_FTell, (CrtFile *stream)) {
    CALL(CRT_LockFile, stream);
    uint32_t result = CALL(Crt_FTellLocked, stream);
    CALL(CRT_UnlockFile, stream);
    return result;
}
