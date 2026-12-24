#include "../decomp.h"

typedef struct CardProbe_5b3c30 {
    uint16_t id;      /* 0x00 */
    uint8_t  side;    /* 0x02 */
    uint8_t  pad;     /* 0x03 */
    uint16_t bits;    /* 0x04 */
    uint16_t zero06;  /* 0x06 */
    uint16_t zero08;  /* 0x08 */
    uint16_t zero0a;  /* 0x0a */
    uint16_t zero0c;  /* 0x0c */
    uint16_t zero0e;  /* 0x0e */
    uint16_t zero10;  /* 0x10 */
    uint16_t zero12;  /* 0x12 */
} CardProbe_5b3c30;
_Static_assert(offsetof(CardProbe_5b3c30, id) == 0x00 &&
               offsetof(CardProbe_5b3c30, side) == 0x02 &&
               offsetof(CardProbe_5b3c30, pad) == 0x03 &&
               offsetof(CardProbe_5b3c30, bits) == 0x04 &&
               offsetof(CardProbe_5b3c30, zero06) == 0x06 &&
               offsetof(CardProbe_5b3c30, zero08) == 0x08 &&
               offsetof(CardProbe_5b3c30, zero0a) == 0x0a &&
               offsetof(CardProbe_5b3c30, zero0c) == 0x0c &&
               offsetof(CardProbe_5b3c30, zero0e) == 0x0e &&
               offsetof(CardProbe_5b3c30, zero10) == 0x10 &&
               offsetof(CardProbe_5b3c30, zero12) == 0x12 &&
               sizeof(CardProbe_5b3c30) == 20, "CardProbe_5b3c30");

/* scans five 0x90-byte entries for a live card and tests/commits it */
GAME_FN(0x5b3c30, CDECLCALL, uint32_t, CardProbe_Check_5b3c30, (uint32_t param_1, uint32_t param_2)) {
    uint8_t *p = (uint8_t *)0xa56044 + (param_1 & 1u) * 0xd44u;
    int level;
    for (level = 5; level < 10; level++, p += 0x90) {
        uint32_t val = FIELD(uint32_t, p, 0);
        if ((val & 0xfffu) == 0) continue;
        CardProbe_5b3c30 probe;
        probe.zero06 = 0;
        probe.zero08 = 0;
        probe.zero0a = 0;
        probe.zero0c = 0;
        probe.zero0e = 0;
        probe.zero10 = 0;
        probe.zero12 = 0;
        probe.id = (uint16_t)(val & 0xfffu);
        probe.pad = 0;
        probe.bits = (uint16_t)(((((val >> 12) & 1u) + (((val >> 24) & 0x7fu) << 1)) << 5) & 0x1fe0u);
        probe.side = (uint8_t)(param_1 & 1u);
        if ((uint16_t)CALL_CDECL(0x4022e0, (uint32_t)probe.id) == (uint16_t)param_2) {
            if (CALL_CDECL(0x57e160, &probe, param_1, param_1, (uint32_t)level) != 0)
                return 1;
        }
    }
    return 0;
}
