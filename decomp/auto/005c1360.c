#include "../decomp.h"

/* stores *p to a global, scales it by two volume-like factors (/127 each), and passes it to vtable slot 0x34 of the global object */
GAME_FN(0x5c1360, CDECLCALL, uint32_t, Audio_SetMusicVolume, (int32_t *p)) {
    int32_t v = *p;
    void **obj;
    int32_t local;
    uint32_t idx, r;
    int32_t t;

    GAME_VAR(int32_t, ADDR(Music_Volume)) = v;
    obj = GAME_VAR(void **, ADDR(Music_Stream));
    if (obj == NULL) {
        return ((uint32_t)v & 0xffffff00u) | 1u;
    }
    idx = ((uint32_t)Music_Current & 0xfffffffu) << 4;
    t = (int32_t)((uint32_t)FIELD(int32_t, (uint8_t *)ADDR(Music_TableVolumes), idx) * (uint32_t)v);
    t = t / 127;
    t = (int32_t)((uint32_t)t * (uint32_t)GAME_VAR(int32_t, ADDR(Music_AudibleVolume)));
    t = t / 127;
    local = t;
    {
        uint32_t *vtbl = (uint32_t *)*obj;
        uint32_t arg = CALL(Audio_VolumeToDecibels, &local);
        r = CALL_THIS(vtbl[0x34 / 4], GAME_VAR(void *, ADDR(Music_Stream)), arg);
    }
    if (r != 0) {
        return r & 0xffffff00u;
    }
    return 1;
}
