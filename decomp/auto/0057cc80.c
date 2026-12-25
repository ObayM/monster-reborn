#include "../decomp.h"

GAME_FN(0x57cc80, CDECLCALL, uint32_t, Cost_JigenBakudan, (uint32_t param)) {
    uint16_t value = *(uint16_t *)(param + 2);
    uint8_t flags = GAME_VAR(uint8_t, Duel_Phase);

    if ((((uint8_t)value ^ flags) & 1) == 0 && (flags & 0xe) == 2) {
        CALL(Place_Tribute, value & 1, (value >> 1) & 0x1f);
    }
    return 1;
}
