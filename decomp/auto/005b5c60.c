#include "../decomp.h"

/* returns 1 if the active side's board has a card whose computed value lies in [1000, 1999] */
GAME_FN(0x5b5c60, CDECLCALL, uint32_t, CheckBoardValueRange_5b5c60, (uint8_t *param)) {
    uint8_t *tbl = &GAME_VAR(uint8_t, Place_Card);
    uint32_t out[3] = { 0, 0, 0 };
    uint32_t b;
    uint32_t base;
    uint16_t w;
    int32_t esi;
    int32_t edi;

    b = param[2] & 1;
    if (CALL(sub_5a0dd0, b) == 0) {
        return 0;
    }

    w = *(uint16_t *)(param + 2);
    if (CALL(Monster_CanAttack, (uint32_t)(w & 1), (uint32_t)((w >> 1) & 0x1f), 1u) == 0) {
        return 0;
    }

    b = param[2] & 1;
    base = (1u - b) * 0xd44u;
    esi = 0;
    edi = 0;
    do {
        if (*(uint32_t *)(tbl + base + esi) & 0xfffu) {
            CALL(Monster_CalcStats, 1u - b, (uint32_t)edi, (uint32_t)(uint8_t *)out);
            b = param[2] & 1;
            base = (1u - b) * 0xd44u;
            if (tbl[base + esi + 6] & 1) {
                if ((int32_t)out[2] >= 1000 && (int32_t)out[2] < 2000) {
                    return 1;
                }
            } else {
                if ((int32_t)out[1] >= 1000 && (int32_t)out[1] < 2000) {
                    return 1;
                }
            }
        }
        esi += 0x90;
        edi += 1;
    } while (esi <= 0x240);
    return 0;
}
