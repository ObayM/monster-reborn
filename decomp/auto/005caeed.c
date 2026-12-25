#include "../decomp.h"

/* unlocks a FILE: the counterpart of CRT_LockFile */
GAME_FN(0x5caeed, CDECLCALL, void, CRT_UnlockFile, (uint32_t file)) {
    if (file >= 0x5f1c18 && file <= 0x5f1e78) {
        CALL(Crt_Unlock, ((int32_t)(file - 0x5f1c18) >> 5) + 0x1c);
        return;
    }
    WIN32(LeaveCriticalSection, file + 0x20);
}
