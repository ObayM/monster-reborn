#include "../decomp.h"

/* copies param_1 (including its terminator) to param_1 + param_2 using memmove */
GAME_FN(0x5c77fe, CDECLCALL, void, Str_CopyToOffset_5c77fe, (uint8_t *param_1, uint32_t param_2)) {
    if (param_2 != 0) {
        uint32_t len = CALL_CDECL(0x5c6070, param_1);
        CALL_CDECL(0x5c38c0, param_1 + param_2, param_1, len + 1);
    }
}
