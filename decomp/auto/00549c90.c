#include "../types/asset_list.h"

/* Unloads slots in a range whose age has reached the threshold. */
GAME_FN(0x549c90, THISCALL, void, AssetList_UnloadOld, (AssetList *self, int32_t start, int32_t end, int32_t threshold)) {
    for (int32_t i = start; i < end; i++) {
        if (((int32_t *)self->age.data)[i] >= threshold) {
            VCALL(self, ASSETLIST_UNLOAD, i);
        }
    }
}
