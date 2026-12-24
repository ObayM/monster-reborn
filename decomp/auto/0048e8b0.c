#include "../decomp.h"

GAME_FN(0x48e8b0, THISCALL, uint32_t, Plugin_CreateAudioReader_48e8b0, (uint8_t *self)) {
    uint32_t local;
    uint32_t hmodule = FIELD(uint32_t, self, 4);

    if (hmodule == 0) {
        return 0;
    }

    uint32_t createInstance = CALL_STD(GAME_VAR(uint32_t, 0x5da1c8), hmodule, (uint32_t)0x5ec8c8);
    if (createInstance == 0) {
        return 0;
    }

    local = 0;
    CALL_STD(createInstance, (uint32_t)&local, (uint32_t)0x5ec8b4);
    return local;
}
