#include "../types/asset_list.h"

/* Bumps the age of every slot. */
GAME_FN(0x549cd0, THISCALL, uint32_t, AssetList_Age, (AssetList *self)) {
    int32_t i;
    for (i = 0; i < self->count; i++) {
        ((int32_t *)self->age.data)[i] = ((int32_t *)self->age.data)[i] + 1;
    }
    return (uint32_t)i;
}
