#include "../decomp.h"

GAME_FN(0x58a140, CDECLCALL, uint32_t, Run_TimeSeal, (uint8_t *obj)) {
    uint32_t result = (uint32_t)obj;

    if ((obj[4] & 4) == 0) {
        uint32_t bit = obj[2] & 1;
        result = CALL(Player_ChangeFlag, 1 - bit, 1, 1);
    }

    return result & 0xffff0000u;
}
