#include "../decomp.h"

/* fclose: locks the stream, closes it, unlocks; if flag 0x40 is set just clears flags */
GAME_FN(0x5c52ba, CDECLCALL, int32_t, Crt_FClose, (uint32_t stream)) {
    int32_t result = -1;
    if ((FIELD(uint8_t, stream, 0xc) & 0x40) == 0) {
        CALL(CRT_LockFile, stream);
        result = (int32_t)CALL(Crt_FCloseLocked, stream);
        CALL(CRT_UnlockFile, stream);
    } else {
        FIELD(uint32_t, stream, 0xc) = 0;
    }
    return result;
}
