#include "../decomp.h"

/* calls virtual method vtable[1] on the element at index in the 16-byte-stride array at this+0xa6c,
   passing the element's own address as `this` */
GAME_FN(0x464500, THISCALL, uint32_t, DeckTable_HideNewBadge, (uint8_t *self, int index)) {
    uint8_t *entry = (uint8_t *)(*(int *)(self + 0xa6c) + index * 0x10);
    uint32_t vtbl = *(uint32_t *)entry;
    return CALL_THIS(*(uint32_t *)(vtbl + 4), entry);
}
