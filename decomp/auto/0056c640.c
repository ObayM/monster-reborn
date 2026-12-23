#include "../decomp.h"

/* Adds a record pointed to by param_1 to one of two per-player tables (selected by bit 12),
   storing param_2 in a parallel word array and bumping the table's entry count byte */
GAME_FN(0x56c640, CDECLCALL, void, CardRecord_Add_56c640, (uint32_t *param_1, uint32_t param_2)) {
    uint32_t v = *param_1;
    uint32_t sel = (v >> 12) & 1;
    uint8_t *cnt = (uint8_t *)0xa55d6c + 0xd44u * sel;
    uint32_t b = *cnt;

    if ((v & 0xfff) != 0) {
        uint32_t r1 = CALL_CDECL(0x4022e0, v & 0xfff);
        if ((uint16_t)r1 >= 0x780) {
            uint32_t r2 = CALL_CDECL(0x4022e0, (*param_1) & 0xfff);
            if ((uint16_t)r2 <= 0x783)
                return;
        }
        {
            uint32_t *dst = (uint32_t *)(0xa5686c + 4u * (b + 0x351u * sel));
            uint32_t w, nb;
            CALL_CDECL(0x5675c0, dst, param_1);
            *(uint16_t *)(0xa569e8 + 2u * (b + 0x6a2u * sel)) = (uint16_t)param_2;
            w = *(uint16_t *)cnt;
            nb = ((((w + 1u) & 0xffu) ^ (w & 0xffu)) ^ w) & 0xffffu;
            *(uint16_t *)cnt = (uint16_t)nb;
        }
    }
}
