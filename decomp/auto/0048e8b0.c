#include "../types/audio_reader.h"

/* loads "CreateInstance" from the module and calls it with "AudioReaderPlugin" to create the plugin object */
GAME_FN(0x48e8b0, THISCALL, uint32_t, Module_CreateAudioReader, (Module *self)) {
    uint32_t *slot = (uint32_t *)guest_frame();
    *slot = (uint32_t)self;
    if (self->handle == 0) {
        return 0;
    }
    uint32_t create_instance = WIN32(GetProcAddress, self->handle, STR(0x5ec8c8, "CreateInstance"));
    if (create_instance == 0) {
        return 0;
    }
    *slot = 0;
    CALL_STD(create_instance, slot, STR(0x5ec8b4, "AudioReaderPlugin"));
    return *slot;
}
