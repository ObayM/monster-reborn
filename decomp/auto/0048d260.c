#include "../decomp.h"

/* updates a flag from its shadow byte and, when the front-end is in the right mode, lazily creates and notifies a device object */
GAME_FN(0x48d260, THISCALL, void, sub_48d260, (uint8_t *self, uint32_t *arg)) {
    uint32_t g;
    uint32_t v;
    uint32_t vtbl;

    if (self[0x10] == 0) { self[0x10] = self[0x11]; return; }

    {
        uint8_t *p = (uint8_t *)GAME_VAR(uint32_t, 0x5f3400);
        if (p[4] != 1) { self[0x10] = self[0x11]; return; }
        if (*(uint32_t *)(p + 0xc) != 0x100) { self[0x10] = self[0x11]; return; }
    }

    g = GAME_VAR(uint32_t, 0x5f2fb8);

    if (*(uint32_t *)(g + 0x3b4) == 0) {
        uint32_t res = CALL_CDECL(0x54d760);
        v = *(uint32_t *)(g + 0x3b0);
        CALL_THIS(*(uint32_t *)(v + 4), (void *)(g + 0x3b0));
        if (res != 0) {
            *(uint32_t *)(g + 0x3b4) = res;
            *(uint32_t *)(g + 0x3bc) = g + 0x3b0;
            *(uint32_t *)(g + 0x3b8) = g + 0x3b0;
        }
        v = *(uint32_t *)(g + 0x3b4);
        vtbl = *(uint32_t *)v;
        CALL_THIS(*(uint32_t *)(vtbl + 0x68), (void *)v, 0x320, 0x258, 0);
        v = *(uint32_t *)(g + 0x3b4);
        *(uint8_t *)(v + 0x7a) = 1;
    }

    v = *(uint32_t *)(g + 0x3b4);
    vtbl = *arg;
    CALL_THIS(*(uint32_t *)(vtbl + 0xc), (void *)arg, v, 0, 0, 0, 0, 0);
    self[0x10] = self[0x11];
}
