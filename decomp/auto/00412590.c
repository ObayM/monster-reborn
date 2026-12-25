#include "../decomp.h"

/* takes one shared pointer out of a vector: moves the later ones down and destroys the last */
GAME_FN(0x412590, THISCALL, uint32_t *, Vector_EraseGameScreen, (uint8_t *self, uint32_t *at))
{
    uint32_t *end = FIELD(uint32_t *, self, 8);
    for (uint32_t *to = at, *from = at + 4; from != end; to += 4, from += 4) { CALL_THIS(FIELD(uint32_t, *to, 4), to); if (from[2]) { to[2] = (uint32_t)from; to[3] = from[3]; FIELD(uint32_t, from[3], 8) = (uint32_t)to; from[3] = (uint32_t)to; } to[1] = from[1]; }
    end = FIELD(uint32_t *, self, 8);
    for (uint32_t *p = end - 4; p != end; p += 4) CALL_THIS(FIELD(uint32_t, *p, 0), p, 0);
    FIELD(uint32_t, self, 8) -= 0x10;
    return at;
}
