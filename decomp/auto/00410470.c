#include "../decomp.h"

/* destroys the embedded shared references and owned nested object, then tears down the contained array */
GAME_FN(0x410470, THISCALL, uint32_t, sub_410470, (uint8_t *self)) {
    uint8_t *edi = self + 0x70;
    uint8_t *next;

    FIELD(uint32_t, self, 0x00) = 0x5da688;
    FIELD(uint32_t, edi, 0x00) = 0x5da680;

    next = (uint8_t *)(uintptr_t)FIELD(uint32_t, edi, 0x08);
    if (next != 0) {
        if (next == edi) {
            uint8_t *obj = (uint8_t *)(uintptr_t)FIELD(uint32_t, edi, 0x04);
            if (obj != 0) {
                while (FIELD(uint32_t, obj, 0x5c) != 0) {
                    CALL_THIS(0x412830, obj + 0x30);
                }

                FIELD(uint32_t, obj, 0x1c) = 0x5da678;
                CALL_THIS(0x4123c0, obj + 0x1c);
                FIELD(uint32_t, obj, 0x1c) = 0x5da448;

                uint8_t *esi = obj + 0x04;
                next = (uint8_t *)(uintptr_t)FIELD(uint32_t, obj, 0x0c);
                FIELD(uint32_t, esi, 0x00) = 0x5da670;

                if (next != 0) {
                    if (next == esi) {
                        CALL_CDECL(0x54a2d0, FIELD(uint32_t, esi, 0x04));
                    } else {
                        FIELD(uint32_t, next, 0x0c) = FIELD(uint32_t, esi, 0x0c);
                        uint8_t *prev = (uint8_t *)(uintptr_t)FIELD(uint32_t, esi, 0x0c);
                        FIELD(uint32_t, prev, 0x08) = FIELD(uint32_t, esi, 0x08);
                    }
                    FIELD(uint32_t, esi, 0x0c) = 0;
                    FIELD(uint32_t, esi, 0x08) = 0;
                }

                FIELD(uint32_t, esi, 0x04) = 0;
                FIELD(uint32_t, esi, 0x00) = 0x5da448;
                CALL_CDECL(0x54a2d0, obj);
            }

            FIELD(uint32_t, edi, 0x0c) = 0;
            FIELD(uint32_t, edi, 0x08) = 0;
        } else {
            FIELD(uint32_t, next, 0x0c) = FIELD(uint32_t, edi, 0x0c);
            uint8_t *prev = (uint8_t *)(uintptr_t)FIELD(uint32_t, edi, 0x0c);
            FIELD(uint32_t, prev, 0x08) = FIELD(uint32_t, edi, 0x08);
            FIELD(uint32_t, edi, 0x0c) = 0;
            FIELD(uint32_t, edi, 0x08) = 0;
        }
    }

    FIELD(uint32_t, edi, 0x04) = 0;
    FIELD(uint32_t, edi, 0x00) = 0x5da448;

    CALL_THIS(0x55c310, self + 0x48);
    return CALL_STD(0x5c3c2d, self + 0x04, 0x10, 4, 0x412260);
}
