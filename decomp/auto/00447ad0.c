#include "../decomp.h"

/* replaces an embedded intrusive shared-reference node and repairs its sharing links */
GAME_FN(0x447ad0, THISCALL, void, SharedRef_Replace_447ad0,
        (void *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4))
{
    uint8_t *src = (uint8_t *)guest_frame() + 0x14;
    uint8_t *node = (uint8_t *)self + 0x9c;
    uint32_t eax;
    uint32_t ecx;

    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;

    CALL_THIS(*(uint32_t *)(*(uint32_t *)self + 0x28), self);

    if (node != src) {
        CALL_THIS(*(uint32_t *)(*(uint32_t *)node + 4), node);

        eax = *(uint32_t *)(src + 8);
        if (eax != 0) {
            *(uint32_t *)(node + 8) = (uint32_t)(uintptr_t)src;
            eax = *(uint32_t *)(src + 0xc);
            *(uint32_t *)(node + 0xc) = eax;
            *(uint32_t *)((uint8_t *)(uintptr_t)eax + 8) = (uint32_t)(uintptr_t)node;
            eax = *(uint32_t *)(src + 8);
            *(uint32_t *)(src + 0xc) = (uint32_t)(uintptr_t)node;
        }
        ecx = *(uint32_t *)(src + 4);
        *(uint32_t *)(node + 4) = ecx;
    } else {
        ecx = *(uint32_t *)(src + 4);
        eax = *(uint32_t *)(src + 8);
    }

    *(uint32_t *)src = 0x5db008;
    if (eax != 0) {
        if (eax == (uint32_t)(uintptr_t)src) {
            if (ecx != 0) {
                uint32_t vt = *(uint32_t *)(uintptr_t)ecx;
                CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 0x24),
                          (void *)(uintptr_t)ecx, 1u);
            }
        } else {
            uint32_t p = *(uint32_t *)(src + 0xc);
            *(uint32_t *)((uint8_t *)(uintptr_t)eax + 0xc) = p;
            uint32_t q = *(uint32_t *)(src + 0xc);
            uint32_t r = *(uint32_t *)(src + 8);
            *(uint32_t *)((uint8_t *)(uintptr_t)q + 8) = r;
        }
    }
}
