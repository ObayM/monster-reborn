#include "../decomp.h"

/* destructor: tears down embedded shared-ref (at 0x70), its owned object, and a 4-element array at 0x04 */
GAME_FN(0x410320, THISCALL, uint32_t, sub_410320, (uint8_t *self)) {
    uint8_t *esi;
    uint8_t *edi;
    uint8_t *next;
    uint8_t *prev;

    FIELD(uint32_t, self, 0x00) = 0x5da688;

    esi = self + 0x70;
    FIELD(uint32_t, esi, 0x00) = STR(0x5da680, "`'A");
    next = (uint8_t *)FIELD(uint32_t, esi, 0x08);
    if (next != 0) {
        if (next == esi) {
            edi = (uint8_t *)FIELD(uint32_t, esi, 0x04);
            if (edi != 0) {
                while (CALL(sub_55c640, edi + 0x30) != 0) {
                    CALL(Cursor_Advance, edi + 0x30);
                }
                FIELD(uint32_t, edi, 0x1c) = STR(0x5da678, "@'A");
                CALL(SharedRef_Release_4123c0, edi + 0x1c);
                FIELD(uint32_t, edi, 0x1c) = 0x5da448;
                FIELD(uint32_t, edi, 0x04) = STR(0x5da670, " 'A");
                CALL(SharedRef_Release_54db00, edi + 0x04);
                FIELD(uint32_t, edi, 0x04) = 0x5da448;
                CALL(sub_54a2d0, edi);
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
    CALL(sub_55c310, self + 0x48);
    return CALL(VectorDtorIterator_5c3c2d, (uint32_t)(self + 0x04), 0x10, 4, AT_SharedRef_Dtor_412260);
}
