#include "../decomp.h"

/* calls the virtual method at vtable index 1 of the embedded object at this+0x60 */
GAME_FN(0x466d70, THISCALL, uint32_t, DeckTable_DropTrunkCard, (void *self, uint32_t arg))
{
    void *obj = (char *)self + 0x60;
    uint32_t *vtbl = *(uint32_t **)obj;
    return CALL_THIS(vtbl[1], obj);
}
