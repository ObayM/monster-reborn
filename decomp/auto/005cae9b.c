#include "../decomp.h"

/* locks a FILE: the 20 built in streams go through the lock table, anything else has its own critical section at +0x20 */
GAME_FN(0x5cae9b, CDECLCALL, void, CRT_LockFile, (uint32_t file)) {
    if (file >= ADDR(Stdio_Files) && file <= 0x5f1e78) {
        CALL(Crt_Lock, ((int32_t)(file - ADDR(Stdio_Files)) >> 5) + 0x1c);
        return;
    }
    WIN32(EnterCriticalSection, file + 0x20);
}
