#include "../decomp.h"

/* CRT _dosmaperr: map an OS error code to errno via table, storing the OS error in _doserrno */
GAME_FN(0x5c84a0, CDECLCALL, void, Errno_MapOsError, (uint32_t oserr)) {
    const uint32_t *entry = (uint32_t *)ADDR(Errno_OsErrorTable);
    int32_t i = 0;

    FIELD(uint32_t, CALL(Crt_GetDosErrnoPtr), 0) = oserr;
    do {
        if (oserr == *entry) {
            FIELD(uint32_t, CALL(Crt_GetErrnoPtr), 0) = *(uint32_t *)(0x5f120c + i * 8);
            return;
        }
        entry += 2;
        i++;
    } while ((uint32_t)entry < ADDR(Locale_StringTable));
    if (oserr >= 0x13 && oserr <= 0x24) {
        FIELD(uint32_t, CALL(Crt_GetErrnoPtr), 0) = 0xd;
        return;
    }
    if (oserr >= 0xbc && oserr <= 0xca) {
        FIELD(uint32_t, CALL(Crt_GetErrnoPtr), 0) = 8;
        return;
    }
    FIELD(uint32_t, CALL(Crt_GetErrnoPtr), 0) = 0x16;
}
