#include "../types/sound.h"

/* The sound with this number, 0 if it can't be loaded. */
GAME_FN(0x560190, THISCALL, uint32_t, SoundList_Get, (SoundList *self, uint32_t index)) {
    if (VCALL(self, ASSETLIST_USE, index, 0xffffffff) != 0) {
        return 0;
    }
    ((int32_t *)self->list.age.data)[index] = 0;
    return (uint32_t)((SoundSlot *)self->sounds.first)[index].sound;
}
