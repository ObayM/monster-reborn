#include "../decomp.h"

/* move-assigns the shared reference embedded at this+0x28 from a stack-passed temporary */
GAME_FN(0x55e0b0, THISCALL, uint32_t, SharedRef_Assign_55e0b0,
        (void *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *node = (uint32_t *)((uint8_t *)self + 0x28);
    uint32_t eax;
    uint32_t ecx;

    if (node != (uint32_t *)(frame + 0x14)) {
        uint32_t vtbl = node[0];
        CALL_THIS(((uint32_t *)(uintptr_t)vtbl)[1], node);

        eax = FIELD(uint32_t, frame, 0x1c);
        if (eax != 0) {
            node[2] = (uint32_t)(uintptr_t)(frame + 0x14);
            eax = FIELD(uint32_t, frame, 0x20);
            node[3] = eax;
            ((uint32_t *)(uintptr_t)eax)[2] = (uint32_t)(uintptr_t)node;
            eax = FIELD(uint32_t, frame, 0x1c);
            FIELD(uint32_t, frame, 0x20) = (uint32_t)(uintptr_t)node;
        }

        ecx = FIELD(uint32_t, frame, 0x18);
        node[1] = ecx;
    } else {
        ecx = FIELD(uint32_t, frame, 0x18);
        eax = FIELD(uint32_t, frame, 0x1c);
    }

    FIELD(uint32_t, frame, 0x14) = 0x5dbe40u;

    if (eax != 0) {
        uint32_t src = (uint32_t)(uintptr_t)(frame + 0x14);
        if (eax == src) {
            if (ecx != 0) {
                uint32_t vtbl = *(uint32_t *)(uintptr_t)ecx;
                uint32_t result = CALL_THIS(((uint32_t *)(uintptr_t)vtbl)[0],
                                            (void *)(uintptr_t)ecx, 1);
                return result;
            }
            return eax;
        } else {
            uint32_t prev = FIELD(uint32_t, frame, 0x20);
            ((uint32_t *)(uintptr_t)eax)[3] = prev;
            uint32_t next = FIELD(uint32_t, frame, 0x20);
            uint32_t result = FIELD(uint32_t, frame, 0x1c);
            ((uint32_t *)(uintptr_t)next)[2] = result;
            return result;
        }
    }

    return eax;
}
