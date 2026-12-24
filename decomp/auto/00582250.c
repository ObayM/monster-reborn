#include "../decomp.h"

/* checks a flag byte against constant 0x4ea via helper 0x569300 */
GAME_FN(0x582250, CDECLCALL, uint32_t, sub_582250, (uint8_t *param)) {
    uint32_t r = CALL_CDECL(0x569300, (uint32_t)(param[2] & 1), 0x4ea);
    return r != 0;
}
