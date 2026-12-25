#include "../decomp.h"

/* computes the max of two values (the second and third dwords) returned by FUN_0056dd30 across 5 active slots of the table at 0xa55d70 */
GAME_FN(0x5aff10, CDECLCALL, void, sub_5aff10, (uint32_t idx, int32_t *outA, int32_t *outB, int32_t skipBusy)) {
    int32_t buf[3];
    int32_t i;
    uint8_t *p;
    int32_t v;

    *outB = 0;
    *outA = 0;
    p = (uint8_t *)(Place_Flags + (idx & 1) * 0xd44);
    for (i = 0; i < 5; i++, p += 0x90) {
        if ((FIELD(uint32_t, p, -6) & 0xfff) != 0) {
            if ((FIELD(uint16_t, p, 0) & 2) != 0) {
                CALL(Monster_CalcStats, idx, i, buf);
            } else {
                if (skipBusy != 0)
                    continue;
                FIELD(uint16_t, p, 0) = (uint16_t)(FIELD(uint16_t, p, 0) | 2);
                CALL(Monster_CalcStats, idx, i, buf);
                FIELD(uint16_t, p, 0) = (uint16_t)(FIELD(uint16_t, p, 0) & 0xfffd);
            }
            v = *outA;
            if (!(v > buf[1]))
                v = buf[1];
            *outA = v;
            v = *outB;
            if (!(v > buf[2]))
                v = buf[2];
            *outB = v;
        }
    }
}
