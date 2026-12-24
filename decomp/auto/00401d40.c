#include "../decomp.h"

/* validates arguments and forwards to the worker routine, returning E_INVALIDARG on bad input */
GAME_FN(0x401d40, CDECLCALL, uint32_t, sub_401d40_ValidateAndCall, (uint32_t a, uint32_t b, int32_t count)) {
    if (a != 0 && b != 0 && count >= 1) {
        return CALL_CDECL(0x401cc0, a, b, count);
    }
    return 0x80070057;
}
