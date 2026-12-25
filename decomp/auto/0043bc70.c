#include "../decomp.h"

/* updates selection direction index from cursor position and layout rectangles */
GAME_FN(0x43bc70, THISCALL, void, ScrollBar_FindPartAtPointer, (uint32_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t frame_addr = (uint32_t)(uintptr_t)frame;

    if (self[0x3c] != 1) {
        CALL(ScrollBar_SetHitRegion, self);
        return;
    }

    uint32_t r1 = CALL_THIS(((uint32_t *)(uintptr_t)self[0])[9], self,
                            (void *)(frame + 0x18));
    uint32_t target = *(volatile uint32_t *)(uintptr_t)(r1 + 4);
    CALL_THIS(((uint32_t *)(uintptr_t)*(volatile uint32_t *)(uintptr_t)target)[1],
              (void *)(uintptr_t)target,
              (void *)(frame + 0x10), (void *)(frame + 0x14));

    *(volatile uint32_t *)(frame + 0x18) = ADDR(SharedRef_MouseVtable);
    uint32_t nxt = *(volatile uint32_t *)(frame + 0x20);
    if (nxt != 0) {
        if (nxt == frame_addr + 0x18) {
            uint32_t o = *(volatile uint32_t *)(frame + 0x1c);
            if (o != 0) {
                CALL_THIS(((uint32_t *)(uintptr_t)*(volatile uint32_t *)(uintptr_t)o)[9],
                          (void *)(uintptr_t)o, 1);
            }
        } else {
            uint32_t prv = *(volatile uint32_t *)(frame + 0x24);
            *(volatile uint32_t *)(uintptr_t)(nxt + 0xc) = prv;
            uint32_t prv2 = *(volatile uint32_t *)(frame + 0x24);
            uint32_t nxt2 = *(volatile uint32_t *)(frame + 0x20);
            *(volatile uint32_t *)(uintptr_t)(prv2 + 0x8) = nxt2;
        }
    }

    uint32_t ux = *(volatile uint32_t *)(frame + 0x10) - (self[6] + self[5]);
    uint32_t uy = *(volatile uint32_t *)(frame + 0x14) - (self[8] + self[7]);
    self[9] = 0;

    if ((int32_t)uy >= 0 && (int32_t)uy < (int32_t)self[0x10] && (int32_t)ux >= 0) {
        uint32_t eax = self[0x11];
        uint32_t ecx = self[0x13];
        if ((int32_t)ux < (int32_t)(ecx + eax * 2)) {
            if ((int32_t)ux < (int32_t)eax) {
                self[9] = 0xffffffffu;
            } else if ((int32_t)ux >= (int32_t)(ecx + eax)) {
                self[9] = 1;
            }
        }
    }

    if ((int32_t)uy >= 0x35 && (int32_t)uy < 0x55) {
        uint32_t computed;
        if (self[0xb] == 3) {
            computed = self[0xc];
        } else {
            int32_t den = (int32_t)(self[0x17] - self[0x16]);
            int32_t d1  = (int32_t)(self[0x13] - self[0x12]);
            int32_t d2  = (int32_t)(self[0x15] - self[0x16]);
            int32_t prod = (int32_t)((uint32_t)d1 * (uint32_t)d2);
            int32_t sum = (int32_t)((uint32_t)prod + (uint32_t)(den / 2));
            computed = (uint32_t)(sum / den);
        }
        uint32_t base = self[0x11];
        if ((int32_t)ux >= (int32_t)(base + computed)) {
            if ((int32_t)ux < (int32_t)(self[0x12] + base + computed)) {
                self[9] = 3;
                self[0xc] = computed;
            }
        }
    }
}
