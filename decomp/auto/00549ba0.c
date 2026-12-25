#include "../types/asset_list.h"

/* Loads one slot if it isn't loaded yet, and notes its priority. */
GAME_FN(0x549ba0, THISCALL, uint32_t, AssetList_Load, (AssetList *self, int32_t idx, int32_t val)) {
    if (val != -1) {
        ((int32_t *)self->priority.data)[idx] = val;
        ((int32_t *)self->age.data)[idx] = 0;
    }
    if (((uint8_t *)self->loaded.data)[idx] != 0) {
        return 0;
    }
    ((uint8_t *)self->loaded.data)[idx] = 1;
    return VCALL(self, ASSETLIST_LOAD_SLOT, idx);
}
