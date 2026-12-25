#include "../decomp.h"

/* validates three arguments and forwards them to AnsiToWide_401c70, else returns E_INVALIDARG */
GAME_FN(0x401d10, CDECLCALL, uint32_t, sub_401d10, (uint32_t p1, uint32_t p2, int32_t p3)) {
    if (p1 == 0 || p2 == 0 || p3 < 1) {
        return 0x80070057;
    }
    return CALL(AnsiToWide_401c70, p1, p2, (uint32_t)p3);
}
