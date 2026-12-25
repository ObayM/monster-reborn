#include "../decomp.h"

/* checks a flag word against global state and conditionally calls CheckFlag_577b30 */
GAME_FN(0x57cc80, CDECLCALL, uint32_t, sub_57cc80, (uint32_t param)) {
    uint16_t value = *(uint16_t *)(param + 2);
    uint8_t flags = GAME_VAR(uint8_t, 0xa577fa);

    if ((((uint8_t)value ^ flags) & 1) == 0 && (flags & 0xe) == 2) {
        CALL(CheckFlag_577b30, value & 1, (value >> 1) & 0x1f);
    }
    return 1;
}
