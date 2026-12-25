#include "../decomp.h"

/* locale-aware string comparison using the multibyte lead-byte table at Codepage_LeadByteFlags */
GAME_FN(0x5c362b, CDECLCALL, int32_t, Multibyte_CompareLocale, (const uint8_t *p1, const uint8_t *p2)) {
    if (Codepage_IsMultibyte == 0) {
        return (int32_t)CALL(Crt_StrCmp, p1, p2);
    }

    CALL(Crt_Lock, 0x19);

    for (;;) {
        uint16_t a = *p1;
        uint8_t first1 = *p1;
        p1++;

        if ((FIELD(uint8_t, (void *)ADDR(Codepage_LeadByteFlags), (uint32_t)first1) & 4) != 0) {
            uint8_t second1 = *p1;
            if (second1 == 0) {
                a = 0;
            } else {
                a = (uint16_t)(((uint16_t)first1 << 8) | second1);
                p1++;
            }
        }

        uint16_t b = *p2;
        uint8_t first2 = *p2;
        p2++;

        if ((FIELD(uint8_t, (void *)ADDR(Codepage_LeadByteFlags), (uint32_t)first2) & 4) != 0) {
            uint8_t second2 = *p2;
            if (second2 == 0) {
                b = 0;
            } else {
                b = (uint16_t)(((uint16_t)first2 << 8) | second2);
                p2++;
            }
        }

        if (a != b) {
            CALL(Crt_Unlock, 0x19);
            return (b < a) ? 1 : -1;
        }

        if (a == 0) {
            CALL(Crt_Unlock, 0x19);
            return 0;
        }
    }
}
