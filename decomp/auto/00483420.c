#include "../types/deck_store.h"

/* Writes to its own path unless the current data came from another file. */
GAME_FN(0x483420, THISCALL, uint32_t, SaveFile_Save, (SaveFile *self)) {
    if (FIELD(uint8_t, self, 0x31) != 0) {
        return 1;
    }
    return CALL(SaveFile_Write, self, (uint32_t)&self->path);
}
