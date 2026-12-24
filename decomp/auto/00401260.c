#include "../decomp.h"

/* fills a GUID-like block at self+0x290, then asks a device interface (via its vtable) about a 0x24-byte params struct and stores the resulting count */
GAME_FN(0x401260, THISCALL, int32_t, sub_401260, (void *self))
{
    uint8_t *p = (uint8_t *)self;
    uint32_t buf[9];
    uint32_t obj, vtbl, fn;
    int32_t r;
    int i;

    *(uint32_t *)(p + 0x290) = GAME_VAR(uint32_t, 0x5ddac0);
    *(uint32_t *)(p + 0x294) = GAME_VAR(uint32_t, 0x5ddac4);
    *(uint32_t *)(p + 0x298) = GAME_VAR(uint32_t, 0x5ddac8);
    *(uint32_t *)(p + 0x29c) = GAME_VAR(uint32_t, 0x5ddacc);

    for (i = 0; i < 9; i++) buf[i] = 0;
    buf[0] = 0x24;

    obj = *(uint32_t *)(p + 4);
    vtbl = *(uint32_t *)obj;
    fn = *(uint32_t *)(vtbl + 0x84);
    r = (int32_t)CALL_THIS(fn, vtbl, obj, (uint32_t)(p + 0x290), (uint32_t)buf, 0);

    if (r >= 0) {
        *(uint32_t *)(p + 0x30) = 0x01000001;
        *(uint32_t *)(p + 0x27c) = buf[4] * 3;
        r = 0;
    }
    return r;
}
