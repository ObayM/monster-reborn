#include "../decomp.h"

/* sets a byte field and forwards the value to the object's virtual method */
GAME_FN(0x494d50, THISCALL, uint32_t, MusicPlayer_SetLooping, (uint8_t *self, uint32_t value)) {
    self[0x2c] = (uint8_t)value;
    uint8_t *obj = *(uint8_t **)(self + 8);
    uint32_t vtbl = *(uint32_t *)obj;
    uint32_t fn = *(uint32_t *)(vtbl + 0x44);
    CALL_THIS(fn, obj, value);
    return 0;
}
