#include "../decomp.h"

/* shared-reference assignment: releases old target and re-links circular references */
GAME_FN(0x490ec0, THISCALL, uint32_t, SharedRef_Assign_490ec0,
        (void *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t adjusted = (uint32_t)(uintptr_t)self -
                        *(uint32_t *)((uintptr_t)self - 4);
    uint32_t node = adjusted - 0x4c;
    uint8_t *arg1_slot = frame + 4;
    uint32_t eax;
    uint32_t ecx;

    if (node != (uint32_t)(uintptr_t)arg1_slot) {
        uint32_t vtbl = *(uint32_t *)(uintptr_t)node;
        CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 4), (void *)(uintptr_t)node);

        eax = *(uint32_t *)(frame + 0xc);
        if (eax != 0) {
            *(uint32_t *)(uintptr_t)(node + 8) = (uint32_t)(uintptr_t)arg1_slot;
            eax = *(uint32_t *)(frame + 0x10);
            *(uint32_t *)(uintptr_t)(node + 0xc) = eax;
            *(uint32_t *)(uintptr_t)(eax + 8) = node;
            eax = *(uint32_t *)(frame + 0xc);
            *(uint32_t *)(frame + 0x10) = node;
        }

        ecx = *(uint32_t *)(frame + 8);
        *(uint32_t *)(uintptr_t)(node + 4) = ecx;
    } else {
        ecx = *(uint32_t *)(frame + 8);
        eax = *(uint32_t *)(frame + 0xc);
    }

    *(uint32_t *)(frame + 4) = 0x5dbe40u;

    if (eax == 0) {
        return 0;
    }

    if (eax == (uint32_t)(uintptr_t)arg1_slot) {
        if (ecx == 0) {
            return eax;
        }
        {
            uint32_t vtbl = *(uint32_t *)(uintptr_t)ecx;
            return CALL_THIS(*(uint32_t *)(uintptr_t)vtbl,
                             (void *)(uintptr_t)ecx, 1);
        }
    }

    {
        uint32_t a4 = *(uint32_t *)(frame + 0x10);
        ecx = a4;
        *(uint32_t *)(uintptr_t)(eax + 0xc) = ecx;
        a4 = *(uint32_t *)(frame + 0x10);
        eax = *(uint32_t *)(frame + 0xc);
        *(uint32_t *)(uintptr_t)(a4 + 8) = eax;
    }

    return eax;
}
