#include "../decomp.h"

/* destructor-like cleanup: tears down embedded array members, frees heap ranges */
GAME_FN(0x473f60, THISCALL, uint32_t, sub_473f60_473f60, (uint8_t *self)) {
    uint8_t *sub = self + 0x10;

    CALL_STD(0x5c3c2d, (uint32_t)(uintptr_t)(self + 0xf0), 0xc8, 1, 0x448080);

    {
        uint8_t *p = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0xe0);
        uint8_t *end = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0xe4);
        for (; p != end; p += 0x10) {
            uint32_t vt = FIELD(uint32_t, p, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vt, 0), p, 0);
        }
    }
    CALL_CDECL(0x54a2d0, FIELD(uint32_t, self, 0xe0));
    FIELD(uint32_t, self, 0xe0) = 0;
    FIELD(uint32_t, self, 0xe4) = 0;
    FIELD(uint32_t, self, 0xe8) = 0;

    {
        uint32_t rc = FIELD(uint32_t, self, 0x90);
        if (rc != 0) {
            uint8_t *c = (uint8_t *)(uintptr_t)(rc - 1);
            uint8_t v = *c;
            if (v == 0 || v == 0xff) {
                CALL_CDECL(0x54a2d0, c);
            } else {
                *c = (uint8_t)(v - 1);
            }
        }
    }
    FIELD(uint32_t, self, 0x90) = 0;
    FIELD(uint32_t, self, 0x94) = 0;
    FIELD(uint32_t, self, 0x98) = 0;

    FIELD(uint32_t, sub, 0) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), sub, 0x7fffffff);

    {
        uint32_t v74 = FIELD(uint32_t, self, 0x74);
        uint32_t v70 = FIELD(uint32_t, self, 0x70);
        uint32_t moved = CALL_CDECL(0x479750, v74, v74, v70);
        CALL_STD(0x413a00, moved, FIELD(uint32_t, self, 0x74));
        FIELD(uint32_t, self, 0x74) = moved;

        uint8_t *q = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x70);
        uint8_t *qend = (uint8_t *)(uintptr_t)moved;
        for (; q != qend; q += 8) {
            CALL_THIS(0x40f0a0, q, 0);
        }
    }
    CALL_CDECL(0x54a2d0, FIELD(uint32_t, self, 0x70));
    FIELD(uint32_t, self, 0x70) = 0;
    FIELD(uint32_t, self, 0x74) = 0;
    FIELD(uint32_t, self, 0x78) = 0;

    CALL_THIS(0x549630, sub);
    return CALL_THIS(0x45cfe0, self);
}
