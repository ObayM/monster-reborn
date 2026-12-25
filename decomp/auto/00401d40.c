#include "../decomp.h"

/* validates arguments and forwards to the worker routine, returning E_INVALIDARG on bad input */
GAME_FN(0x401d40, CDECLCALL, uint32_t, String_WideToAnsiChecked, (uint32_t out, uint32_t in, int32_t count)) {
    if (out != 0 && in != 0 && count >= 1) {
        return CALL(String_WideToAnsi, out, in, count);
    }
    return 0x80070057;
}
