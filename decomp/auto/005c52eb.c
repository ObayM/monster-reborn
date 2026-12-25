#include "../decomp.h"

/* the C library's fclose, once the file is locked */
GAME_FN(0x5c52eb, CDECLCALL, int, Crt_FCloseLocked, (uint32_t file)) {
    int result = -1;
    if (FIELD(uint8_t, file, 0xc) & 0x83) {
        result = CALL(Crt_Flush, file);
        CALL(Crt_FreeBuffer, file);
        if ((int)CALL(CRT_Close, FIELD(uint32_t, file, 0x10)) < 0) {
            result = -1;
        } else if (FIELD(uint32_t, file, 0x1c)) {
            CALL(Crt_Free, FIELD(uint32_t, file, 0x1c));
            FIELD(uint32_t, file, 0x1c) = 0;
        }
    }
    FIELD(uint32_t, file, 0xc) = 0;
    return result;
}
