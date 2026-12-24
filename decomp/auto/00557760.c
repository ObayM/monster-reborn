#include "../decomp.h"

/* Dispatches a sized operation through two virtual interfaces, with a short path for small sizes. */
GAME_FN(0x557760, CDECLCALL, uint32_t, sub_557760,
        (uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3, int32_t size,
         uint32_t op, uint32_t p6, uint32_t p7)) {
    if (size <= 0) {
        return 0;
    }

    if (size >= 0x100 && op <= 3) {
        uint32_t vt0 = *(uint32_t *)p0;
        switch (op) {
        case 0:
            return CALL_THIS(*(uint32_t *)(vt0 + 0x0c), p0, p1, p2, p3, 0, 0, p7);
        case 1:
            return CALL_THIS(*(uint32_t *)(vt0 + 0x08), p0, p1, p2, p3, 0, 0, p7);
        case 2:
            return CALL_THIS(*(uint32_t *)(vt0 + 0x20), p0, p1, p2, p3, p6, 0, 0, p7);
        default:
            return CALL_THIS(*(uint32_t *)(vt0 + 0x4c), p0, p1, p2, p3, 0, 0, p7);
        }
    }

    uint32_t orig_p1 = p1;
    int32_t orig_size = size;

    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t size_slot = (uint32_t)(frame + 0x20);
    uint32_t p1_slot = (uint32_t)(frame + 0x14);

    uint32_t vt1 = *(uint32_t *)p1;
    CALL_THIS(*(uint32_t *)(vt1 + 0x38), p1, size_slot, p1_slot);

    if (op > 3) {
        return 0xffffffffU;
    }

    uint32_t cur_p0 = ORIG_STACK(uint32_t, 0x10);
    uint32_t cur_p2 = ORIG_STACK(uint32_t, 0x18);
    uint32_t cur_p3 = ORIG_STACK(uint32_t, 0x1c);
    uint32_t cur_p7 = ORIG_STACK(uint32_t, 0x2c);
    uint32_t vt0 = *(uint32_t *)cur_p0;
    switch (op) {
    case 0:
        return CALL_THIS(*(uint32_t *)(vt0 + 0x18), cur_p0, orig_p1, cur_p2, cur_p3,
                         (uint32_t)orig_size, 0, 0, cur_p7);
    case 1:
        return CALL_THIS(*(uint32_t *)(vt0 + 0x10), cur_p0, orig_p1, cur_p2, cur_p3,
                         (uint32_t)orig_size, 0, 0, cur_p7);
    case 2:
        return CALL_THIS(*(uint32_t *)(vt0 + 0x20), cur_p0, orig_p1, cur_p2, cur_p3,
                         (uint32_t)orig_size, 0, 0, cur_p7);
    default:
        return CALL_THIS(*(uint32_t *)(vt0 + 0x48), cur_p0, orig_p1, cur_p2, cur_p3,
                         (uint32_t)orig_size, 0, 0, cur_p7);
    }
}
