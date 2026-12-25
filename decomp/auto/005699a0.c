#include "../decomp.h"

/* face-up cards of this kind whose effect works */
GAME_FN(0x5699a0, CDECLCALL, uint32_t, Field_CountActive, (uint32_t player, uint32_t cardKey))
{
    return CALL(Field_CountActiveExcept, player, cardKey, 0xffffffff);
}
