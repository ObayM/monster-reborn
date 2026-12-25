#include "../decomp.h"

/* clears an indexed flag and its entry, then notifies the object through vtable slot 0x3c */
GAME_FN(0x549be0, THISCALL, void, AssetList_Unload, (uint8_t *self, uint32_t index)) {
    uint8_t *flags = *(uint8_t **)(self + 0x10);

    if (flags[index] != 0) {
        flags[index] = 0;
        *(uint32_t *)(*(uint8_t **)(self + 0x28) + index * 4) = 0;
        CALL_THIS(*(uint32_t *)(*(uint32_t *)self + 0x3c), self, index);
    }
}
