#include "../decomp.h"

/* passes the argument on to the object at 0x20 */
GAME_FN(0x55c9b0, THISCALL, uint32_t, SceneStack_ForwardSlot4, (uint8_t *self, uint32_t a))
{
    uint32_t *obj = FIELD(uint32_t *, self, 0x20);
    if (obj) CALL_THIS(FIELD(uint32_t, *obj, 4), obj, a);
    return 0;
}
