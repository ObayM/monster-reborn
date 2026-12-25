#include "../decomp.h"

/* Scans the character string on the object and returns whether any token matches the supplied value. */
GAME_FN(0x563c60, THISCALL, uint32_t, String_ContainsToken, (void *self, uint32_t token)) {
    uint32_t eax = FIELD(uint32_t, self, 0x36c);
    uint8_t *p;

    if (eax != 0) {
        p = (uint8_t *)FIELD(uint32_t, self, 0x368);
        if (p == NULL) {
            p = (uint8_t *)ADDR(String_Empty);
        }

        eax = (eax & 0xffffff00u) | (uint32_t)*p;
        if ((uint8_t)eax != 0) {
            for (;;) {
                uint32_t edi;

                eax &= 0xffu;
                p++;

                edi = eax & 0xffu;
                if ((((const uint8_t *)0xa59841u)[edi] & 4u) != 0) {
                    uint32_t high = ((uint32_t)(int32_t)(signed char)*p) << 8;
                    eax |= high;
                    p++;
                }

                if (eax == token) {
                    eax = (eax & 0xffffff00u) | 1u;
                    return eax;
                }

                eax = (eax & 0xffffff00u) | (uint32_t)*p;
                if ((uint8_t)eax == 0) {
                    break;
                }
            }
        }
    }

    eax &= 0xffffff00u;
    return eax;
}
