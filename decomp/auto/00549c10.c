#include "../decomp.h"

/* forwards to virtual method at vtable offset 0x10 with (0, this->field_4, arg) */
GAME_FN(0x549c10, THISCALL, uint32_t, AssetList_UnloadAllByPriority, (uint32_t *self, uint32_t param)) {
    return CALL_THIS(((uint32_t *)*self)[4], self, 0, self[1], param);
}
