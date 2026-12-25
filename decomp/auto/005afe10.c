#include "../decomp.h"

/* Finds up to maxCount matching cards, numbers them sequentially and returns how many were numbered */
GAME_FN(0x5afe10, CDECLCALL, uint32_t, NumberMatchingCards_5afe10, (uint32_t p1, uint32_t p2, uint32_t p3, int32_t maxCount)) {
    uint32_t id = CALL(Card_GetId, p2);
    int32_t bound = (int32_t)CALL(Selection_Build, p1, id, p3 & 0xffff);
    int32_t count = 0;

    if (maxCount > 0) {
        while (count < bound) {
            int32_t idx = (int32_t)CALL(Duel_SelectCard, p1, p2, p3);
            if (idx < 0) break;
            CALL(sub_40caa0, (uint32_t)idx);
            count++;
            CALL(sub_40cc60, (uint32_t)idx, (uint32_t)count);
            if (count >= maxCount) break;
        }
    }

    GAME_VAR(uint16_t, 0xa558b4) = (uint16_t)count;
    return (uint32_t)count;
}
