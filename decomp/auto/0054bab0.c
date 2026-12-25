#include "../decomp.h"

/* sets the mode byte and reports success */
GAME_FN(0x54bab0, THISCALL, uint32_t, NoMovie_SetModeByte, (void *self, uint8_t mode)) {
    FIELD(uint8_t, self, 4) = mode;
    return 0;
}
