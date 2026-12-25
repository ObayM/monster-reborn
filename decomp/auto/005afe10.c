#include "../decomp.h"

GAME_FN(0x5afe10, CDECLCALL, uint32_t, Cpu_PickCards, (uint32_t p1, uint32_t p2, uint32_t p3, int32_t maxCount)) {
    uint32_t id = CALL(Card_Kind, p2);
    int32_t bound = (int32_t)CALL(Selection_Build, p1, id, p3 & 0xffff);
    int32_t count = 0;

    if (maxCount > 0) {
        while (count < bound) {
            int32_t idx = (int32_t)CALL(Cpu_ChooseFromSelection, p1, p2, p3);
            if (idx < 0) break;
            CALL(Selection_Pick, (uint32_t)idx);
            count++;
            CALL(Selection_SetNumber, (uint32_t)idx, (uint32_t)count);
            if (count >= maxCount) break;
        }
    }

    GAME_VAR(uint16_t, Dialog_Answer) = (uint16_t)count;
    return (uint32_t)count;
}
