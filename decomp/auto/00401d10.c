#include "../decomp.h"

/* validates three arguments and forwards them to String_AnsiToWide, else returns E_INVALIDARG */
GAME_FN(0x401d10, CDECLCALL, uint32_t, String_AnsiToWideChecked, (uint16_t *dst, const char *src, int32_t count)) {
    if (dst == NULL || src == NULL || count < 1)
        return 0x80070057u;
    return CALL(String_AnsiToWide, dst, src, count);
}
