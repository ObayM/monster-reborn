#include "../decomp.h"

/* first method of everything in the list that isn't switched off */
GAME_FN(0x549490, THISCALL, void, TellAll_549490, (uint8_t *self, uint32_t a))
{
    for (uint32_t *n = *FIELD(uint32_t **, self, 4); n != FIELD(uint32_t *, self, 4); n = (uint32_t *)*n) { uint32_t *obj = (uint32_t *)n[2]; if (!FIELD(uint8_t, obj, 0xc)) CALL_THIS(FIELD(uint32_t, *obj, 0), obj, a); }
}
