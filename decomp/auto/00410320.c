#include "../decomp.h"

/* destructor: tears down embedded shared-ref (at 0x70), its owned object, and a 4-element array at 0x04 */
GAME_FN(0x410320, THISCALL, uint32_t, sub_410320, (uint8_t *self)) {
    uint8_t *esi;
    uint8_t *edi;
    uint8_t *next;
    uint8_t *prev;

    FIELD(uint32_t, self, 0x00) = 0x5da688;

    esi = self + 0x70;
    FIELD(uint32_t, esi, 0x00) = 0x5da680;
    next = (uint8_t *)FIELD(uint32_t, esi, 0x08);
    if (next != 0) {
        if (next == esi) {
            edi = (uint8_t *)FIELD(uint32_t, esi, 0x04);
            if (edi != 0) {
                while (CALL_THIS(0x55c640, edi + 0x30) != 0) {
                    CALL_THIS(0x412830, edi + 0x30);
                }
                FIELD(uint32_t, edi, 0x1c) = 0x5da678;
                CALL_THIS(0x4123c0, edi + 0x1c);
                FIELD(uint32_t, edi, 0x1c) = 0x5da448;
                FIELD(uint32_t, edi, 0x04) = 0x5da670;
                CALL_THIS(0x54db00, edi + 0x04);
                FIELD(uint32_t, edi, 0x04) = 0x5da448;
                CALL_CDECL(0x54a2d0, edi);
            }
        } else {
            prev = (uint8_t *)FIELD(uint32_t, esi, 0x0c);
            FIELD(uint32_t, next, 0x0c) = (uint32_t)prev;
            FIELD(uint32_t, prev, 0x08) = (uint32_t)next;
        }
        FIELD(uint32_t, esi, 0x0c) = 0;
        FIELD(uint32_t, esi, 0x08) = 0;
    }
    FIELD(uint32_t, esi, 0x04) = 0;

    FIELD(uint32_t, esi, 0x00) = 0x5da448;
    CALL_THIS(0x55c310, self + 0x48);
    return CALL_STD(0x5c3c2d, (uint32_t)(self + 0x04), 0x10, 4, 0x412260);
}
