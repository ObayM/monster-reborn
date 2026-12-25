#include "../decomp.h"

/* adjusts the object pointer, stores the argument, and forwards it to a COM-style interface method if present */
GAME_FN(0x490d20, THISCALL, uint32_t, Music_SetVolume, (uint8_t *self, uint32_t value)) {
    uint8_t *self_bytes = (uint8_t *)self;
    uint32_t adjusted = (uint32_t)self - *(uint32_t *)(self_bytes - 4);
    uint8_t *base = (uint8_t *)adjusted;

    *(uint32_t *)(base - 0x28) = value;

    uint32_t obj = *(uint32_t *)(base - 0x18);
    if (obj == 0) {
        return 1;
    }

    uint32_t vtable = *(uint32_t *)(uint32_t)obj;
    uint32_t fn = *(uint32_t *)(vtable + 0x3c);
    return CALL_STD(fn, obj, value);
}
