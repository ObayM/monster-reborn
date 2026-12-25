#include "../types/deck_store.h"

/* Loads another file and blocks saving over the usual one. */
GAME_FN(0x483460, THISCALL, uint32_t, SaveFile_LoadFrom, (SaveFile *self, uint32_t path)) {
    uint32_t result = CALL(SaveFile_Read, self, path, 0);
    if (result == 0) {
        FIELD(uint8_t, self, 0x31) = 1;
        return 0;
    }
    return 1;
}
