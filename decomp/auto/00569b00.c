#include "../decomp.h"

GAME_FN(0x569b00, CDECLCALL, int32_t, Field_CountFaceUpBoth, (uint32_t cardId))
{
    int32_t count1 = (int32_t)CALL(Field_CountFaceUpExcept, 1, cardId, 0xffffffff);
    int32_t count0 = (int32_t)CALL(Field_CountFaceUpExcept, 0, cardId, 0xffffffff);
    return count0 + count1;
}
