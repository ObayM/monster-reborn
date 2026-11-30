#include "../decomp.h"

/* CRT-style check: flush/validate stream, then close underlying handle if flag 0x40 set */
GAME_FN(0x5cb04a, CDECLCALL, int32_t, sub_5cb04a, (int32_t p)) {
    if (CALL_CDECL(0x5cb078, p) != 0) {
        return -1;
    }
    if ((FIELD(uint8_t, p, 0xd) & 0x40) != 0) {
        uint32_t r = CALL_CDECL(0x5ce0d0, FIELD(uint32_t, p, 0x10));
        return r != 0 ? -1 : 0;
    }
    return 0;
}
