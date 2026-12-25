#include "../decomp.h"

/* draws stage-dependent effects and updates target slots keyed by a counter at +0x10 */
GAME_FN(0x450100, THISCALL, void, SpSummonEffect_Draw, (uint8_t *self, void *target)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *slot_arg = (uint32_t *)(frame + 0x18); /* reuses caller's argument slot as scratch */
    uint32_t *slot_0c  = (uint32_t *)(frame + 0x0c);
    uint32_t *slot_10  = (uint32_t *)(frame + 0x10);

    int32_t f10 = *(int32_t *)(self + 0x10);
    if (f10 >= 0x40 && f10 < 0x140) {
        void *vt = *(void **)(self + 0x108);
        CALL_THIS(*(uint32_t *)((uint8_t *)vt + 0x38), (void *)(self + 0x108),
                  (void *)slot_10, (void *)slot_0c);
        int32_t f10b = *(int32_t *)(self + 0x10);
        int32_t tbl = *(int32_t *)(uintptr_t)(ADDR(Math_Cosines) + (((uint32_t)f10b - 0xc0u) & 0x1ffu) * 4u);
        uint32_t width = 0x100u - (uint32_t)(tbl >> 13);
        int32_t half10 = (int32_t)(*slot_10) / 2;
        int32_t half0c = (int32_t)(*slot_0c) / 2;
        uint32_t x = *(uint32_t *)(self + 0x14) - (uint32_t)half10;
        uint32_t y = *(uint32_t *)(self + 0x18) - (uint32_t)half0c;
        CALL(Wipe_JitterRows, (uint32_t)(uintptr_t)target,
                   (uint32_t)(uintptr_t)(self + 0x108), x, y, width, 0u, 0xffu, 0u);
    }

    int32_t f10_2 = *(int32_t *)(self + 0x10);
    if (f10_2 < 0xc0) {
        int32_t q = f10_2 / 16;
        int32_t m = q % 4;
        uint32_t flag = (uint32_t)((*(uint16_t *)(self + 0x1c) >> 14) & 1u);
        uint32_t idx = (uint32_t)m + flag * 4u;
        *slot_arg = idx;

        void *obj1 = *(void **)(self + 0xcc);
        void *vt1 = *(void **)obj1;
        CALL_THIS(*(uint32_t *)vt1, obj1, (void *)slot_arg);

        uint32_t idx1 = *slot_arg;
        void *vt7c = *(void **)(self + 0x7c);
        CALL_THIS(*(uint32_t *)((uint8_t *)vt7c + 8), (void *)(self + 0x7c),
                  idx1, 0xffffffffu);

        uint32_t idx2 = *slot_arg;
        void *arr = *(void **)(self + 0xa4);
        uint32_t aaddr = (uint32_t)(uintptr_t)arr + idx2 * 4u;
        *(uint32_t *)(uintptr_t)aaddr = 0;

        uint32_t idx3 = *slot_arg;
        void *list = *(void **)(self + 0xdc);
        uint32_t laddr = (uint32_t)(uintptr_t)list + idx3 * 8u + 4u;
        void *obj2 = *(void **)(uintptr_t)laddr;

        void *vt2 = *(void **)obj2;
        CALL_THIS(*(uint32_t *)((uint8_t *)vt2 + 0x38), obj2,
                  (void *)slot_10, (void *)slot_0c);

        int32_t f10_3 = *(int32_t *)(self + 0x10);
        int32_t tbl2 = *(int32_t *)(uintptr_t)(ADDR(Math_Cosines) + (((uint32_t)f10_3 - 0x60u) & 0x1ffu) * 4u);
        int32_t alpha = tbl2 >> 8;
        if (alpha > 0xff) alpha = 0xff;

        int32_t half10b = (int32_t)(*slot_10) / 2;
        int32_t half0cb = (int32_t)(*slot_0c) / 2;
        uint32_t x2 = *(uint32_t *)(self + 0x14) - (uint32_t)half10b;
        uint32_t y2 = *(uint32_t *)(self + 0x18) - (uint32_t)half0cb;

        void *vtt = *(void **)target;
        CALL_THIS(*(uint32_t *)((uint8_t *)vtt + 0x48), target, obj2, x2, y2,
                  (uint32_t)alpha, 0u, 0u, 0u);
    }
}
