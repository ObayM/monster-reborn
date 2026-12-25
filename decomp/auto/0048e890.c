#include "../types/audio_reader.h"

/* releases the loaded module handle held by this object, if any */
GAME_FN(0x48e890, THISCALL, void, Module_Unload, (Module *self)) {
    if (self->handle != 0) {
        WIN32(FreeLibrary, self->handle);
        self->handle = 0;
    }
}
