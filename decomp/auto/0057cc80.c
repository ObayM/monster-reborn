#include "../decomp.h"

/* checks a flag word against global state and conditionally calls Place_Tribute */
GAME_FN(0x57cc80, CDECLCALL, uint32_t, sub_57cc80, (uint32_t param)) {
    uint16_t value = *(uint16_t *)(param + 2);
    uint8_t flags = GAME_VAR(uint8_t, Duel_Phase);

    if ((((uint8_t)value ^ flags) & 1) == 0 && (flags & 0xe) == 2) {
        CALL(Place_Tribute, value & 1, (value >> 1) & 0x1f);
    }
    return 1;
}
