#include "../types/asset_list.h"

/* Unloads slots in a range whose priority is at most the limit. */
GAME_FN(0x549c30, THISCALL, void, AssetList_UnloadByPriority, (AssetList *self, int32_t start, int32_t end, int32_t limit)) {
    for (int32_t i = start; i < end; i++) {
        if (((int32_t *)self->priority.data)[i] <= limit) {
            VCALL(self, ASSETLIST_UNLOAD, i);
        }
    }
}
