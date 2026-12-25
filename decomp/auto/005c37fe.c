#include "../decomp.h"

/* appends a value to a global dynamic pointer array (begin Exit_TableStart, end Exit_TableEnd), growing it by 0x10 bytes when full; returns the value or 0 on failure */
GAME_FN(0x5c37fe, CDECLCALL, uint32_t, Exit_AddFunction, (uint32_t value)) {
    uint32_t ret;
    uint32_t cur;
    uint32_t size;

    CALL(Crt_LockExit);
    size = CALL(Crt_Msize, Exit_TableStart);
    cur = Exit_TableEnd;
    if (size < cur - Exit_TableStart + 4) {
        uint32_t sz2 = CALL(Crt_Msize, Exit_TableStart);
        uint32_t np = CALL(Crt_Realloc, Exit_TableStart, sz2 + 0x10);
        if (np == 0) {
            ret = 0;
            CALL(Crt_UnlockExit);
            return ret;
        }
        int32_t diff = (int32_t)(Exit_TableEnd - Exit_TableStart);
        Exit_TableStart = np;
        cur = np + (uint32_t)(diff >> 2) * 4;
        Exit_TableEnd = cur;
    }
    *(uint32_t *)cur = value;
    Exit_TableEnd += 4;
    ret = value;
    CALL(Crt_UnlockExit);
    return ret;
}
