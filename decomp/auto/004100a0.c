#include "../types/deck_store.h"

/* destructor: resets the vtable, releases the path string's shared text and runs base cleanup */
GAME_FN(0x4100a0, THISCALL, uint32_t, SaveFile_Destruct, (SaveFile *self)) {
    *(uint32_t *)self = ADDR(SaveFile_Vtable);
    CALL(GameFile_Close, self);

    char *text = self->path.text;
    if (text) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }

    self->path.text = NULL;
    self->path.length = 0;
    self->path.room = 0;

    return CALL(GameFile_Destruct, self);
}
