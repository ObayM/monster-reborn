#include "../decomp.h"

/* renders two rotated sprite passes for an entity */
static int32_t Sar32(int32_t v, unsigned n)
{
    n &= 31;
    if (v < 0) return (int32_t)~(~(uint32_t)v >> n);
    return (int32_t)((uint32_t)v >> n);
}

GAME_FN(0x4505d0, THISCALL, uint32_t, ActivateEffect_Draw, (uint8_t *self, uint32_t arg1))
{
    int32_t local_18, local_1c;
    int32_t flag;
    uint32_t slot;
    int32_t ebx;
    uint32_t fn, obj, idx, a2, off;

    fn = *(uint32_t *)(*(uint32_t *)(self + 0xac) + 0x38);
    CALL_THIS(fn, self + 0xac, (uint32_t)&local_1c, (uint32_t)&local_18);

    off = (*(uint32_t *)(self + 0x10) - 0x80) & 0x1ff;
    ebx = ((int32_t *)0xa52ee8)[off];

    if ((int32_t)((uint32_t)ebx & 0xffffff00u) < 0x10000)
        flag = Sar32(ebx, 8);
    else
        flag = 0xff;

    obj = *(uint32_t *)(self + 0x70);
    slot = (uint32_t)(*(uint8_t *)(self + 0x1c)) * 2 + 1;
    fn = *(uint32_t *)(*(uint32_t *)obj);
    CALL_THIS(fn, (uint8_t *)obj, (uint32_t)&slot);
    idx = slot;
    fn = *(uint32_t *)(*(uint32_t *)(self + 0x20) + 8);
    CALL_THIS(fn, self + 0x20, idx, 0xffffffffu);
    *(uint32_t *)(*(uint32_t *)(self + 0x48) + idx * 4) = 0;
    a2 = *(uint32_t *)(*(uint32_t *)(self + 0x80) + idx * 8 + 4);
    CALL(Sprite_DrawBlendedRotated, arg1, a2,
               *(int32_t *)(self + 0x14), *(int32_t *)(self + 0x18),
               *(int32_t *)(self + 0x10) / 2, ebx, ebx, flag);

    {
        int32_t y = *(int32_t *)(self + 0x18) - local_18 / 2;
        int32_t x = *(int32_t *)(self + 0x14) - local_1c / 2;
        fn = *(uint32_t *)(*(uint32_t *)arg1 + 0x48);
        CALL_THIS(fn, (uint8_t *)arg1, (uint32_t)(self + 0xac),
                  (uint32_t)x, (uint32_t)y, (uint32_t)Sar32(ebx, 9), 0, 0, 0);
    }

    obj = *(uint32_t *)(self + 0x70);
    slot = (uint32_t)(*(uint8_t *)(self + 0x1c)) * 2;
    fn = *(uint32_t *)(*(uint32_t *)obj);
    CALL_THIS(fn, (uint8_t *)obj, (uint32_t)&slot);
    idx = slot;
    fn = *(uint32_t *)(*(uint32_t *)(self + 0x20) + 8);
    CALL_THIS(fn, self + 0x20, idx, 0xffffffffu);
    *(uint32_t *)(*(uint32_t *)(self + 0x48) + idx * 4) = 0;
    a2 = *(uint32_t *)(*(uint32_t *)(self + 0x80) + idx * 8 + 4);
    return CALL(Sprite_DrawBlendedRotated, arg1, a2,
                      *(int32_t *)(self + 0x14), *(int32_t *)(self + 0x18),
                      *(int32_t *)(self + 0x10), ebx, ebx, flag);
}
