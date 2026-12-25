#include "../decomp.h"

/* Every surface adds itself to the registry, so it can be restored after a mode change. */
GAME_FN(0x4a9cc0, THISCALL, uint32_t *, Surface_Construct, (uint32_t *self))
{
    uint8_t *p = (uint8_t *)self;
    uint32_t locals[4];
    uint8_t tmp;

    locals[1] = (uint32_t)self;
    tmp = ORIG_STACK(uint8_t, 0x0b);
    locals[2] = ORIG_STACK(uint32_t, 0x14);
    locals[3] = ORIG_STACK(uint32_t, 0x18);

    p[0x0c] = 0;
    p[0x28] = 0;
    *(uint32_t *)(p + 0x10) = 0;
    *(uint32_t *)(p + 0x2c) = 0;
    p[0x44] = tmp;
    *(uint32_t *)(p + 0x48) = 0;
    *(uint32_t *)(p + 0x4c) = 0;
    *(uint32_t *)(p + 0x50) = 0;
    *(uint32_t *)(p + 0x00) = ADDR(Surface_Vtable);
    *(uint32_t *)(p + 0x3c) = 0;
    *(uint32_t *)(p + 0x40) = 0;
    *(uint32_t *)(p + 0x04) = 0;
    *(uint32_t *)(p + 0x08) = 0;

    CALL(Surface_ResetKeyColor, self);

    p[0x68] = 1;
    *(uint32_t *)(p + 0x6c) = 0;
    *(uint32_t *)(p + 0x70) = 0;
    *(uint32_t *)(p + 0x74) = 0;
    p[0x78] = 0;
    p[0x79] = 0;
    p[0x7b] = 0;
    p[0x7c] = 0;
    p[0x30] = 0;
    p[0x7d] = 0;
    *(uint32_t *)(p + 0x34) = 0;
    *(uint32_t *)(p + 0x38) = 0;

    locals[0] = (uint32_t)self;
    CALL(SurfaceSet_Insert, (void *)0x5f6d78, &locals[2], &locals[0]);

    p[0x7a] = 0;
    return self;
}
