#include "../decomp.h"

/* constructs a temporary in its own argument slots, then either destroys it or links it into a doubly-linked list */
GAME_FN(0x4a7a90, THISCALL, uint32_t, sub_4a7a90, (uint8_t *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t cv, w, p4, p3;

    CALL_THIS(0x4a7f20, self, FIELD(uint32_t, self, 8), 1, frame + 0x10);

    cv = FIELD(uint32_t, frame, 0x18);
    FIELD(uint32_t, frame, 0x10) = 0x5dc6c8u;

    if (cv != 0) {
        if (cv == (uint32_t)(frame + 0x10)) {
            w = FIELD(uint32_t, frame, 0x14);
            return CALL_CDECL(0x54a2d0, w);
        }
        p4 = FIELD(uint32_t, frame, 0x1c);
        FIELD(uint32_t, (uint8_t *)cv, 0xc) = p4;
        p4 = FIELD(uint32_t, frame, 0x1c);
        p3 = FIELD(uint32_t, frame, 0x18);
        FIELD(uint32_t, (uint8_t *)p4, 0x8) = p3;
        return p4;
    }
    return 0;
}
