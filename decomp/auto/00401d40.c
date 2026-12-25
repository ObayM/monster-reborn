#include "../decomp.h"

/* validates arguments and forwards to the worker routine, returning E_INVALIDARG on bad input */
GAME_FN(0x401d40, CDECLCALL, uint32_t, String_WideToAnsiChecked, (uint32_t a, uint32_t b, int32_t count)) {
    if (a != 0 && b != 0 && count >= 1) {
        return CALL(String_WideToAnsi, a, b, count);
    }
    return 0x80070057;
}
