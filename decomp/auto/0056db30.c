#include "../decomp.h"

GAME_FN(0x56db30, CDECLCALL, uint32_t, Place_HasMark, (uint32_t side, uint32_t idx, uint32_t kind))
{
    return (int32_t)CALL(Place_FindMark, side, idx, kind) >= 0;
}
