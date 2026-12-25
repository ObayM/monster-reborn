#include "../decomp.h"

GAME_FN(0x5709d0, CDECLCALL, uint32_t, Player_HasMark, (uint32_t a, uint32_t b)) {
    int32_t r = (int32_t)CALL(Place_FindMark, a, 0xb, b);
    return r >= 0;
}
