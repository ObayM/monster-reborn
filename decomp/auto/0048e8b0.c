#include "../decomp.h"

/* loads "CreateInstance" from the module and calls it with "AudioReaderPlugin" to create the plugin object */
GAME_FN(0x48e8b0, THISCALL, uint32_t, Plugin_CreateAudioReader_48e8b0, (uint8_t *self)) {
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0);
    *slot = (uint32_t)self;
    uint32_t hmodule = FIELD(uint32_t, self, 4);
    if (hmodule == 0) {
        return 0;
    }
    uint32_t createInstance = CALL_STD(GAME_VAR(uint32_t, 0x5da1c8), hmodule, (uint32_t)0x5ec8c8);
    if (createInstance == 0) {
        return 0;
    }
    *slot = 0;
    CALL_STD(createInstance, (uint32_t)slot, (uint32_t)0x5ec8b4);
    return *slot;
}
