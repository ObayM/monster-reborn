#include "../decomp.h"

/* Letter size, the line height follows from it. */
GAME_FN(0x5630f0, THISCALL, void, TextStyle_SetSize, (void *self, uint32_t value)) {
    FIELD(uint32_t, self, 0x18) = value;
    FIELD(uint32_t, self, 0x20) = value;
    FIELD(uint32_t, self, 0x0c) = FIELD(uint32_t, self, 0x08) + value;
}
