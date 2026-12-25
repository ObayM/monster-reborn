#include "../decomp.h"

/* invokes virtual slot 0x18 with this, 0, field at +4, and argument */
GAME_FN(0x549c70, THISCALL, uint32_t, AssetList_UnloadAllOld, (uint32_t *self, uint32_t arg)) {
    uint32_t fn = *(uint32_t *)(self[0] + 0x18);
    return CALL_THIS(fn, self, 0, self[1], arg);
}
