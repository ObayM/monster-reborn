#include "../types/sound.h"

/* constructor: calls the base ctor, stores the top byte of `this` in the vector's allocator byte
 * (a quirk of the original), zeroes the vector, sets the vtable */
GAME_FN(0x55ff10, THISCALL, uint32_t, SoundList_Construct, (SoundList *self)) {
    CALL(AssetList_Construct, &self->list);
    self->sounds.alloc = (uint8_t)((uint32_t)self >> 24);
    self->sounds.first = NULL;
    self->sounds.last = NULL;
    self->sounds.end = NULL;
    self->list.vtbl = ADDR(SoundList_Vtable);
    return (uint32_t)self;
}
