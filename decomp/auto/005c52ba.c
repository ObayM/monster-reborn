#include "../decomp.h"

/* fclose: locks the stream, closes it, unlocks; if flag 0x40 is set just clears flags */
GAME_FN(0x5c52ba, CDECLCALL, int32_t, fclose_5c52ba, (uint32_t stream)) {
    int32_t result = -1;
    if ((FIELD(uint8_t, stream, 0xc) & 0x40) == 0) {
        CALL_CDECL(0x5cae9b, stream);
        result = (int32_t)CALL_CDECL(0x5c52eb, stream);
        CALL_CDECL(0x5caeed, stream);
    } else {
        FIELD(uint32_t, stream, 0xc) = 0;
    }
    return result;
}
