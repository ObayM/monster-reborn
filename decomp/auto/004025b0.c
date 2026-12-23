#include "../decomp.h"

/* returns the default (empty) string at 0x5f23d4 for a null object, otherwise the substring at +0x212 */
GAME_FN(0x4025b0, CDECLCALL, uint32_t, sub_4025b0_4025b0, (uint32_t obj)) {
    if (obj == 0) {
        return 0x5f23d4;
    }
    return CALL_CDECL(0x402560, obj + 0x212);
}
