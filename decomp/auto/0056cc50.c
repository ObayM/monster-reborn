#include "../decomp.h"

/* decrements the entry count for bank param1&1 and shifts its parallel arrays down from index param2 */
GAME_FN(0x56cc50, CDECLCALL, uint32_t, Array_RemoveAt_56cc50, (uint32_t param1, int32_t param2)) {
    uint32_t idx = param1 & 1u;
    uint32_t off = idx * 0xd44u;
    uint16_t *countPtr = (uint16_t *)(0xa55d6cu + off);
    uint16_t oldCount = *countPtr;

    if (param2 >= (int32_t)(oldCount & 0xffu)) {
        return 0;
    }

    uint16_t newWord = (uint16_t)((oldCount & 0xff00u) | ((oldCount - 1u) & 0xffu));
    *countPtr = newWord;

    uint32_t newCount = newWord & 0xffu;
    if (param2 < (int32_t)newCount) {
        uint32_t i = (uint32_t)param2;
        uint32_t *pA = (uint32_t *)(0xa5686cu + off + (uint32_t)param2 * 4u);
        uint16_t *pB = (uint16_t *)(0xa569e8u + off + (uint32_t)param2 * 2u);

        for (;;) {
            CALL_CDECL(0x5675c0, pA, pA + 1);
            *pB = pB[1];

            uint32_t currentCount = *countPtr & 0xffu;
            i++;
            pA++;
            pB++;
            if (!((int32_t)i < (int32_t)currentCount)) {
                break;
            }
        }
    }

    return 1;
}
