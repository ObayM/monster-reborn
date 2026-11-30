#include "../decomp.h"

/* maps a 16-bit id to a small index (1..14), or 0 if it doesn't match */
GAME_FN(0x569660, CDECLCALL, uint32_t, Id_ToIndex_569660, (uint32_t id)) {
    uint32_t p = id & 0xffff;
    if (p <= 0x42d) {
        if (p == 0x42d) {
            return 7;
        }
        p = p - 0x149;
        if (p <= 5) {
            return p + 1;
        }
        return p & 0xffff0000;
    }
    if (p <= 0x60b) {
        if (p == 0x60b) {
            return 0xe;
        }
        p = p - 0x465;
        if (p <= 5) {
            return p + 8;
        }
        return p & 0xffff0000;
    }
    return 0;
}
