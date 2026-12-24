#include "../decomp.h"

/* the C library's fclose, once the file is locked */
GAME_FN(0x5c52eb, CDECLCALL, int, fclose_lk_5c52eb, (uint32_t file)) {
    int result = -1;
    if (FIELD(uint8_t, file, 0xc) & 0x83) {
        result = CALL_CDECL(0x5cb078, file);
        CALL_CDECL(0x5cb01f, file);
        if ((int)CALL_CDECL(0x5caf3f, FIELD(uint32_t, file, 0x10)) < 0) {
            result = -1;
        } else if (FIELD(uint32_t, file, 0x1c)) {
            CALL_CDECL(0x5c50aa, FIELD(uint32_t, file, 0x1c));
            FIELD(uint32_t, file, 0x1c) = 0;
        }
    }
    FIELD(uint32_t, file, 0xc) = 0;
    return result;
}
