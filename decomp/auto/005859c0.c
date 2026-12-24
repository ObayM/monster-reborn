#include "../decomp.h"

GAME_FN(0x5859c0, CDECLCALL, uint32_t, sub_5859c0, (uint8_t *param)) {
    uint32_t result = CALL_CDECL(0x578b60, (uint32_t)(param[2] & 1), 2);
    return result & 0xffff0000u;
}
