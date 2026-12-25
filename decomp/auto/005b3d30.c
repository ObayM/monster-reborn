#include "../decomp.h"

GAME_FN(0x5b3d30, CDECLCALL, uint32_t, sub_5b3d30, (uint32_t param)) {
    uint32_t r1 = CALL(sub_5b0330, param, param);
    uint32_t r2 = CALL(sub_5b0330, param, 1u - param);
    uint32_t diff = r2 - r1;
    uint16_t threshold = (&GAME_VAR(uint16_t, Player_LifePoints))[(param & 1u) * 0x6a2u];
    return (int32_t)diff >= (int32_t)threshold;
}
