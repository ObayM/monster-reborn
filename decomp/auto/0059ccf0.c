#include "../decomp.h"

/* scans two groups of five entries and posts an event when a flagged entry maps to value 0x15 */
GAME_FN(0x59ccf0, CDECLCALL, void, CheckFlags_PostEvent_59ccf0, (void)) {
    uint32_t group;

    for (group = 0; group < 2; group++) {
        uint32_t index;
        uint32_t eax = group & 1u;
        uint32_t ecx = eax + eax * 2u;
        uint8_t *ptr;

        ecx = ecx + ecx * 8u;
        ecx <<= 1;
        ecx -= eax;
        ecx <<= 4;
        ecx += eax;
        ptr = (uint8_t *)0x0a5604a + ecx * 4u;

        for (index = 5; index < 10; index++) {
            uint32_t value = *(uint16_t *)(ptr - 6) & 0xfffu;

            if (value != 0 && (*ptr & 2u) != 0) {
                if ((uint16_t)CALL_CDECL(0x4025d0, value) == 0x15) {
                    uint32_t arg1 = (group != 0) ? 0x80b1u : 0xb1u;
                    CALL_CDECL(0x5b9170, arg1, index, 1, 0);
                }
            }

            ptr += 0x90;
        }
    }
}
