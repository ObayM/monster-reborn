#include "../decomp.h"

/* CRT lock acquire: locks one of the static _iob-style entries via _lock(index), otherwise EnterCriticalSection on the object's embedded lock at +0x20 */
GAME_FN(0x5cae9b, CDECLCALL, void, CRT_LockFile_5cae9b, (uint32_t p)) {
    if (p >= 0x5f1c18 && p <= 0x5f1e78) {
        CALL_CDECL(0x5c646e, ((int32_t)(p - 0x5f1c18) >> 5) + 0x1c);
        return;
    }
    CALL_STD(GAME_VAR(uint32_t, 0x5da1fc), p + 0x20);
}
