#include "../decomp.h"

GAME_FN(0x5699c0, CDECLCALL, int32_t, Field_CountActiveBoth, (uint32_t cardKey))
{
    int32_t count1 = (int32_t)CALL(Field_CountActiveExcept, 1, cardKey, 0xffffffff);
    int32_t count0 = (int32_t)CALL(Field_CountActiveExcept, 0, cardKey, 0xffffffff);
    return count0 + count1;
}
