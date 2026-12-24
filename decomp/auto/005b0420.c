#include "../decomp.h"

/* scan a per-slot card list: first for an entry whose lookup value is < 3, then for one matching the short table at 0x5efb1c */
GAME_FN(0x5b0420, CDECLCALL, int32_t, Slot_CardScan_5b0420, (uint32_t slot))
{
    uint32_t sel = slot & 1u;
    uint32_t base = sel * 0xd44u;
    const uint8_t *cntp = (const uint8_t *)(0xa55d68u + base);
    const uint16_t *ep = (const uint16_t *)(0xa56434u + base);
    const uint16_t *tp;
    int32_t i;
    uint16_t w;
    int32_t r;

    if (*cntp != 0) {
        i = 0;
        do {
            w = ep[i * 2];
            r = (int32_t)CALL_CDECL(0x5be190, (uint32_t)(w & 0xfffu));
            if (r < 3)
                return i;
            i++;
        } while (i < (int32_t)(uint32_t)*cntp);
    }

    tp = (const uint16_t *)0x5efb1c;
    do {
        i = 0;
        if (*cntp != 0) {
            do {
                w = ep[i * 2];
                r = (int32_t)CALL_CDECL(0x4022e0, (uint32_t)(w & 0xfffu));
                if ((uint16_t)r == *tp)
                    return i;
                i++;
            } while (i < (int32_t)(uint32_t)*cntp);
        }
        tp++;
    } while (tp < (const uint16_t *)0x5efb4e);

    return -1;
}
