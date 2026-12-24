#include "../decomp.h"

GAME_FN(0x5b48d0, CDECLCALL, uint32_t, sub_5b48d0, (uint8_t *param)) {
    uint32_t flag = FIELD(uint8_t, param, 2) & 1;
    return CALL_CDECL(0x5aef10, flag);
}
