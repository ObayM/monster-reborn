#include "../types/game_file.h"

/* Wraps the file's data in the scrambled YPK1 form unless it already is. */
GAME_FN(0x542230, THISCALL, uint32_t, GameFile_Encode, (GameFile *self)) {
    if (*(uint32_t *)self->data == 0x314b5059) {
        return 1;
    }
    if (self->encoded) {
        return 1;
    }

    uint32_t size = self->size;
    uint32_t total = size + 4;
    uint32_t *block = (uint32_t *)WIN32(GlobalAlloc, 0x10, total + 1);
    uint8_t *bytes = (uint8_t *)block;
    bytes[total] = 0;

    for (uint32_t i = 0; i < size; i++) {
        uint8_t c = self->memory[i];
        bytes[i + 4] = (uint8_t)(((c & 0x0f) << 4) + (c >> 4)) ^ 0xcc;
    }

    *block = 0x314b5059;
    VCALL(self, GAMEFILE_CLOSE);

    self->memory = bytes;
    self->data = (uint8_t *)block;
    self->size = total;
    self->encoded = 0;
    return 0;
}
