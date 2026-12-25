#include "../decomp.h"

GAME_FN(0x57c2b0, CDECLCALL, uint32_t, Target_VanitysFiend, (uint32_t param_1, uint32_t param_2)) {
    uint32_t high = (param_2 >> 8) & 0xff;
    uint32_t low = param_2 & 1;
    uint32_t index;

    if (high >= 5) {
        return 0;
    }

    index = high * 0x90 + low * 0xd44;

    if ((GAME_VAR(uint16_t, ADDR(Place_Card) + index) & 0xfff) == 0) {
        return 0;
    }

    return (GAME_VAR(uint32_t, ADDR(Place_State) + index) >> 3) & 1;
}
