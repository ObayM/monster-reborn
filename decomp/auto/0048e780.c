#include "../types/audio_reader.h"

/* destructor: restore the vtable, unload the DLL and let go of the path string */
GAME_FN(0x48e780, THISCALL, void, Module_Destruct, (Module *self)) {
    self->vtbl = ADDR(Module_Vtable);
    CALL(Module_Unload, self);
    if (self->path.text != NULL) {
        uint8_t *users = (uint8_t *)self->path.text - 1;
        uint8_t users_count = *users;
        /* count 0 or 0xff (frozen): nobody else holds the text, free it */
        if ((uint8_t)(users_count + 1) <= 1) {
            CALL(Mem_Free, users);
        } else {
            *users = users_count - 1;
        }
    }
    String_Reset(&self->path);
}
