#include "../decomp.h"

/* deletes an object through its virtual destructor */
GAME_FN(0x491640, THISCALL, void, AudioReader_Release, (uint32_t *self))
{
    if (self) CALL_THIS(*(uint32_t *)*self, self, 1);
}
