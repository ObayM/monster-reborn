#include "../decomp.h"

/* validates three arguments and forwards them to String_AnsiToWide, else returns E_INVALIDARG */
GAME_FN(0x401d10, CDECLCALL, uint32_t, String_AnsiToWideChecked, (uint32_t p1, uint32_t p2, int32_t p3)) {
    if (p1 == 0 || p2 == 0 || p3 < 1) {
        return 0x80070057;
    }
    return CALL(String_AnsiToWide, p1, p2, (uint32_t)p3);
}
