#include "../decomp.h"

/* shows the number of the menu action the pointer stands for */
GAME_FN(0x5bf490, CDECLCALL, void, Pointer_ShowAction, (int32_t action)) {
    void *self = (void *)(uintptr_t)Pointer_Object;
    FIELD(uint32_t, self, 0x108) = action + 1;
    FIELD(uint8_t, self, 0x10c) = 1;
}
