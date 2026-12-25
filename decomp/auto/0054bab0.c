#include "../decomp.h"

/* sets a byte field at offset 4 and reports success */
GAME_FN(0x54bab0, THISCALL, uint32_t, NoMovie_SetModeByte, (void *self, uint8_t value)) {
    FIELD(uint8_t, self, 4) = value;
    return 0;
}
