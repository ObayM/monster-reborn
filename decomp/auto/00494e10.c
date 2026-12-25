#include "../decomp.h"

/* sets a field then forwards the value to the object stored at offset 0x08 via its vtable method 8 */
GAME_FN(0x494e10, THISCALL, uint32_t, MusicPlayer_SetVolume, (uint8_t *self, uint32_t value)) {
    uint8_t *inner;
    uint32_t *vtbl;

    *(uint32_t *)(self + 0x3c) = value;
    inner = *(uint8_t **)(self + 0x08);
    vtbl = *(uint32_t **)inner;
    return CALL_THIS(vtbl[8], inner, value);
}
