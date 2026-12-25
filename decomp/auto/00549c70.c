#include "../types/asset_list.h"

/* Forwards to the unload-old virtual with the whole range. */
GAME_FN(0x549c70, THISCALL, uint32_t, AssetList_UnloadAllOld, (AssetList *self, int32_t arg)) {
    return VCALL(self, ASSETLIST_UNLOAD_OLD, 0, self->count, arg);
}
