#include "../types/deck_store.h"

/* Loads the save from the file's own path; on success saving there is allowed again. */
GAME_FN(0x483440, THISCALL, uint32_t, SaveFile_Load, (SaveFile *self)) {
    uint32_t result = CALL(SaveFile_Read, self, (uint32_t)&self->path, 1);
    if (result == 0) {
        FIELD(uint8_t, self, 0x31) = 0;
        return 0;
    }
    return 1;
}
