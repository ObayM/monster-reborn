#include "../decomp.h"

/* selects a grid cell matching the current position (up to 20 candidates) and dispatches event 1 when confirmed */
GAME_FN(0x4420d0, THISCALL, uint32_t, TypeDialog_HandleInput, (uint8_t *self, uint8_t *param_2))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t eax_val;
    uint32_t *vt;
    uint8_t *obj;
    int32_t i;

    vt = *(uint32_t **)param_2;
    CALL_THIS(vt[1], param_2,
              (uint32_t)(uintptr_t)(frame + 0x14),
              (uint32_t)(uintptr_t)(frame + 0x18));

    eax_val = *(volatile uint32_t *)(self + 0x188);
    *(volatile uint32_t *)(self + 0x18c) = eax_val;
    *(volatile uint32_t *)(self + 0x188) = 0xffffffffu;

    vt = *(uint32_t **)self;
    eax_val = CALL_THIS(vt[6], self);
    if ((eax_val & 0xffu) == 0)
        return eax_val;

    obj = *(uint8_t **)(self + 0x138);
    *(volatile uint32_t *)(frame + 0x2c) = 1u;
    vt = *(uint32_t **)obj;
    CALL_THIS(vt[0], obj, (uint32_t)(uintptr_t)(frame + 0x2c));

    {
        uint32_t idx = *(volatile uint32_t *)(frame + 0x2c);
        vt = *(uint32_t **)(self + 0xe8);
        CALL_THIS(vt[2], self + 0xe8, idx, 0xffffffffu);

        idx = *(volatile uint32_t *)(frame + 0x2c);
        *(volatile uint32_t *)((uint8_t *)*(uint8_t **)(self + 0x110) + idx * 4u) = 0;

        idx = *(volatile uint32_t *)(frame + 0x2c);
        obj = *(uint8_t **)((uint8_t *)*(uint8_t **)(self + 0x148) + idx * 8u + 4);
        vt = *(uint32_t **)obj;
        CALL_THIS(vt[14], obj,
                  (uint32_t)(uintptr_t)(frame + 0x10),
                  (uint32_t)(uintptr_t)(frame + 0x1c));
    }

    {
        int32_t wx = *(volatile int32_t *)(frame + 0x10);
        uint32_t divisor = *(volatile uint32_t *)(*(uint8_t **)(self + 0xf0) + 0xc);
        wx = wx / (int32_t)divisor;
        *(volatile int32_t *)(frame + 0x10) = wx;
    }

    eax_val = 0;
    for (i = 0; i < 0x14; i++) {
        int32_t *p;
        int32_t px, py, x0, y0, wx, wy;
        uint32_t lim;

        p = (int32_t *)(uintptr_t)CALL(TypeDialog_GetCellPos, self,
                (uint32_t)(uintptr_t)(frame + 0x20), (uint32_t)i);
        px = *(volatile int32_t *)p;
        py = *((volatile int32_t *)p + 1);

        x0 = *(volatile int32_t *)(frame + 0x14);
        if (x0 < px) { eax_val = (uint32_t)px; continue; }

        wx = *(volatile int32_t *)(frame + 0x10);
        lim = (uint32_t)px + (uint32_t)wx * 2u;
        if (x0 >= (int32_t)lim) { eax_val = lim; continue; }

        y0 = *(volatile int32_t *)(frame + 0x18);
        if (y0 < py) { eax_val = (uint32_t)y0; continue; }

        wy = *(volatile int32_t *)(frame + 0x1c);
        lim = (uint32_t)py + (uint32_t)wy * 2u;
        if (y0 >= (int32_t)lim) { eax_val = (uint32_t)y0; continue; }

        *(volatile uint32_t *)(self + 0x188) = (uint32_t)i;

        vt = *(uint32_t **)param_2;
        {
            uint32_t r1 = CALL_THIS(vt[11], param_2);
            if ((r1 & 0xffu) == 0) {
                uint32_t r2 = CALL(Keys_IsPressed,
                        (uint8_t *)(uintptr_t)(uint32_t)Keys_Object, 6);
                if ((r2 & 0xffu) == 0) {
                    eax_val = r2;
                    continue;
                }
            }
        }

        *(volatile uint8_t *)(self + 0x19) = 1;
        *(volatile uint32_t *)(self + 0x10) = (uint32_t)i;
        vt = *(uint32_t **)param_2;
        CALL_THIS(vt[6], param_2);
        return CALL(Sound_PlayMenu, 1);
    }
    return eax_val;
}
