#include "../decomp.h"

/* adds a constructed entry to a 9-slot ring buffer, then frees a range of flagged pointers */
GAME_FN(0x462ca0, THISCALL, uint32_t, History_Push_462ca0,
        (uint8_t *self, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6)) {
    uint32_t tmp[4];
    uint32_t args[6];
    uint32_t saved_p5 = p5;
    uint32_t saved_p6 = p6;

    int32_t cur = FIELD(int32_t, self, 0xd8);
    int32_t next = ((int32_t)((uint32_t)cur + 1u)) % 9;
    FIELD(int32_t, self, 0xd8) = next;

    args[0] = p1;
    args[1] = p2;
    args[2] = p3;
    args[3] = p4;
    args[4] = p5;
    args[5] = (uint32_t)(uintptr_t)tmp; /* the argument-6 slot is rewritten with the local object address */

    CALL_THIS(0x462f00, tmp, args);

    p2 = args[1];
    p3 = args[2];

    int32_t slot_idx = FIELD(int32_t, self, 0xd8);
    uint32_t slot_addr = (uint32_t)(uintptr_t)self + (uint32_t)slot_idx * 24u;
    CALL_THIS(0x462d80, (void *)(uintptr_t)slot_addr,
              tmp[0], tmp[1], tmp[2], tmp[3], saved_p5, saved_p6);

    int32_t idx2 = FIELD(int32_t, self, 0xd8);
    int32_t oldest = FIELD(int32_t, self, 0xe0);
    FIELD(int32_t, self, 0xdc) = idx2;
    if (oldest == idx2) {
        FIELD(int32_t, self, 0xe0) = ((int32_t)((uint32_t)oldest + 1u)) % 9;
    }

    uint32_t it = p2;
    if (it != p3) {
        do {
            uint8_t *entry = (uint8_t *)(uintptr_t)it;
            if (*entry != 0) {
                uint32_t ptr = *(uint32_t *)(entry + 4);
                CALL_CDECL(0x54a2d0, ptr);
            }
            it += 8u;
        } while (it != p3);
    }

    return CALL_CDECL(0x54a2d0, p2);
}
