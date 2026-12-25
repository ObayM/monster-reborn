#include "../decomp.h"

GAME_FN(0x569ae0, CDECLCALL, int32_t, Field_CountFaceUp, (uint32_t player, uint32_t cardId))
{
    return (int32_t)CALL(Field_CountFaceUpExcept, player, cardId, -1);
}
