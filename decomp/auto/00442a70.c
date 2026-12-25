#include "../decomp.h"

/* selects a matching region and advances the object's state and event handling */
GAME_FN(0x442a70, THISCALL, void, AttributeDialog_HandleInput, (uint8_t *self, uint8_t *arg2)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t old_value, vtbl, fn, ret, idx, obj, addr, elem;
    uint32_t mask, bit, flags, counter, target, global_ctx;
    int32_t i, px, py, rx, ry, q, divisor;
    int32_t bound_x, bound_y, dividend;

    vtbl = *(uint32_t *)arg2;
    fn = *(uint32_t *)(uintptr_t)(vtbl + 4u);
    CALL_THIS(fn, arg2, frame + 0x18, frame + 0x1c);

    old_value = *(uint32_t *)(self + 0x188);
    *(uint32_t *)(self + 0x18c) = old_value;
    *(uint32_t *)(self + 0x188) = 0xffffffffu;

    vtbl = *(uint32_t *)self;
    fn = *(uint32_t *)(uintptr_t)(vtbl + 0x18u);
    ret = CALL_THIS(fn, self);
    if ((uint8_t)ret == 0) {
        return;
    }

    obj = *(uint32_t *)(self + 0x138);
    *(uint32_t *)(frame + 0x0c) = 0;

    vtbl = *(uint32_t *)(uintptr_t)obj;
    fn = *(uint32_t *)(uintptr_t)vtbl;
    CALL_THIS(fn, (uint8_t *)(uintptr_t)obj, frame + 0x0c);

    idx = *(uint32_t *)(frame + 0x0c);
    vtbl = *(uint32_t *)(self + 0xe8);
    fn = *(uint32_t *)(uintptr_t)(vtbl + 8u);
    CALL_THIS(fn, self + 0xe8, idx, 0xffffffffu);

    addr = *(uint32_t *)(self + 0xe8 + 0x28);
    idx = *(uint32_t *)(frame + 0x0c);
    *(uint32_t *)(uintptr_t)(addr + idx * 4u) = 0;

    addr = *(uint32_t *)(self + 0xe8 + 0x60);
    idx = *(uint32_t *)(frame + 0x0c);
    elem = *(uint32_t *)(uintptr_t)(addr + idx * 8u + 4u);
    vtbl = *(uint32_t *)(uintptr_t)elem;
    fn = *(uint32_t *)(uintptr_t)(vtbl + 0x38u);
    CALL_THIS(fn, (uint8_t *)(uintptr_t)elem, frame + 0x14, frame + 0x20);

    dividend = *(int32_t *)(frame + 0x14);
    addr = *(uint32_t *)(self + 0xf0);
    divisor = *(int32_t *)(uintptr_t)(addr + 4u);
    *(int32_t *)(frame + 0x14) = dividend / divisor;

    i = 0;
    for (;;) {
        addr = CALL(AttributeDialog_GetSlotPos, self, frame + 0x0c, (uint32_t)i);

        px = *(int32_t *)(frame + 0x18);
        rx = *(int32_t *)(uintptr_t)addr;
        ry = *(int32_t *)(uintptr_t)(addr + 4u);

        if (px >= rx) {
            q = *(int32_t *)(frame + 0x14);
            bound_x = (int32_t)((uint32_t)rx + (uint32_t)q * 2u);
            if (px < bound_x) {
                py = *(int32_t *)(frame + 0x1c);
                if (py >= ry) {
                    q = *(int32_t *)(frame + 0x20);
                    bound_y = (int32_t)((uint32_t)ry + (uint32_t)q * 2u);
                    if (py < bound_y) {
                        mask = *(uint32_t *)(self + 0x19c);
                        bit = 1u << ((uint32_t)i & 31u);
                        *(uint32_t *)(self + 0x188) = (uint32_t)i;

                        if ((mask & bit) != 0) {
                            vtbl = *(uint32_t *)arg2;
                            fn = *(uint32_t *)(uintptr_t)(vtbl + 0x2cu);
                            ret = CALL_THIS(fn, arg2);
                            if ((uint8_t)ret == 0) {
                                global_ctx = (uint32_t)Keys_Object;
                                ret = CALL(Keys_IsPressed,
                                                (uint8_t *)(uintptr_t)global_ctx,
                                                6);
                            }
                            if ((uint8_t)ret != 0) {
                                goto success;
                            }
                        }
                    }
                }
            }
        }

        i = i + 1;
        if (i >= 6) {
            return;
        }
    }

success:
    mask = *(uint32_t *)(self + 0x19c);
    bit = 1u << ((uint32_t)i & 31u);
    counter = *(uint32_t *)(self + 0x194);
    flags = *(uint32_t *)(self + 0x10);

    *(uint32_t *)(self + 0x190) = 0;
    mask ^= bit;
    flags |= bit;
    counter += 1u;

    *(uint32_t *)(self + 0x19c) = mask;
    target = *(uint32_t *)(self + 0x198);
    *(uint32_t *)(self + 0x10) = flags;
    *(uint32_t *)(self + 0x194) = counter;

    if (counter == target) {
        *(uint8_t *)(self + 0x19) = 1;
        *(uint32_t *)(self + 0x10) = flags;
    }

    vtbl = *(uint32_t *)arg2;
    fn = *(uint32_t *)(uintptr_t)(vtbl + 0x18u);
    CALL_THIS(fn, arg2);

    CALL(Sound_PlayMenu, 1);
}
