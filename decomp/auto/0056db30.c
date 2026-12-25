#include "../decomp.h"

GAME_FN(0x56db30, CDECLCALL, uint32_t, Place_HasMark, (uint32_t a, uint32_t b, uint32_t c)) {
    int32_t r = (int32_t)CALL(Place_FindMark, a, b, c);
    return r >= 0;
}
