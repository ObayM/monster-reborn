#include "../decomp.h"

/* calls helper with (1 - (flags byte bit0), 1) */
GAME_FN(0x5b1ef0, CDECLCALL, uint32_t, sub_5b1ef0, (uint8_t *param)) {
    uint32_t v = 1u - (uint32_t)(param[2] & 1u);
    return CALL_CDECL(0x56ce40, v, 1u);
}
