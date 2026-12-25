#include "../decomp.h"

GAME_FN(0x56dbe0, CDECLCALL, uint32_t, Place_HasMarkTag, (uint32_t side, uint32_t slot, uint32_t tag))
{
    return (int32_t)CALL(Place_FindMarkTag, side, slot, tag) >= 0;
}
