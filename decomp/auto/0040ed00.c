#include "../decomp.h"

/* Clears an 8-byte entry and invokes the virtual deleting destructor of its object if present */
GAME_FN(0x40ED00, THISCALL, uint32_t, Entry_ClearAndRelease_40ed00, (void *self, uint32_t index))
{
    uint32_t base = *(uint32_t *)((uint8_t *)self + 0x60);
    uint8_t *entry = (uint8_t *)(uint32_t)(base + index * 8);
    uint8_t present = *entry;
    uint32_t object;

    *entry = 0;

    if (present == 0) {
        *(uint32_t *)(entry + 4) = 0;
        return 0;
    }

    object = *(uint32_t *)(entry + 4);
    *(uint32_t *)(entry + 4) = 0;

    if (object != 0) {
        uint32_t vtbl = *(uint32_t *)object;
        uint32_t fn = *(uint32_t *)vtbl;
        CALL_THIS(fn, (void *)object, 1);
    }

    return 0;
}
