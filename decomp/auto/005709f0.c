#include "../decomp.h"

GAME_FN(0x5709f0, CDECLCALL, uint32_t, Player_FindMark, (uint32_t param_1, uint32_t param_2)) {
    return CALL(Place_FindMark, param_1, 0xb, param_2);
}
