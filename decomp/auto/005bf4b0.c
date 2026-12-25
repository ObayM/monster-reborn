#include "../decomp.h"

GAME_FN(0x5bf4b0, CDECLCALL, void, Pointer_HideAction, (void)) {
    void *self = (void *)(uintptr_t)Pointer_Object;
    FIELD(uint32_t, self, 0x108) = 0;
    FIELD(uint8_t, self, 0x10c) = 1;
}
