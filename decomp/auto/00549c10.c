#include "../types/asset_list.h"

/* Forwards to the unload-by-priority virtual with the whole range. */
GAME_FN(0x549c10, THISCALL, uint32_t, AssetList_UnloadAllByPriority, (AssetList *self, int32_t limit)) {
    return VCALL(self, ASSETLIST_UNLOAD_BY_PRIORITY, 0, self->count, limit);
}
