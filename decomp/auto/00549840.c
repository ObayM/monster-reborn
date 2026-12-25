#include "../types/asset_list.h"

/* sets a table of entries, ended by a null or empty name, and initializes the per-entry arrays */
GAME_FN(0x549840, THISCALL, uint32_t, AssetList_SetEntries, (AssetList *self, AssetEntry *list)) {
    if (self->can_refill == 0 && self->count != 0)
        return 0;
    self->entries = list;
    int32_t count = 0;
    for (AssetEntry *entry = list; entry->name != NULL && *entry->name != '\0'; entry++)
        count++;
    VCALL(self, ASSETLIST_SET_COUNT, count);
    for (int32_t i = 0; i < count; i++) {
        AssetEntry *entry = self->entries;
        ((uint32_t *)self->priority.data)[i] = entry->priority;
        ((uint32_t *)self->age.data)[i] = 0;
    }
    return 0;
}
