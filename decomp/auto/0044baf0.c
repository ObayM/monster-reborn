#include "../decomp.h"

/* records a value into the byte buffer at Match_DuelResults and updates the Match_Result state from the tally of the low 2 bits of its entries */
GAME_FN(0x44baf0, CDECLCALL, void, Match_RecordResult, (uint32_t param_1)) {
    int32_t local[4];
    int32_t i, diff;
    uint8_t cnt;

    if (CALL(Duel_KeepsResult) == 0) {
        return;
    }
    FIELD(uint8_t, (uint8_t *)0x5f3257, Match_DuelCount) = (uint8_t)param_1;
    if ((int32_t)CALL(Duel_IsMatch) == 0) {
        Match_Result = param_1;
        return;
    }
    cnt = Match_DuelCount;
    local[0] = 0;
    local[1] = 0;
    local[2] = 0;
    local[3] = 0;
    diff = 0;
    if ((int32_t)cnt > 0) {
        i = 0;
        do {
            uint32_t k = GAME_VAR(uint8_t, ADDR(Match_DuelResults) + i) & 3;
            local[k] = local[k] + 1;
            i++;
        } while (i < (int32_t)cnt);
        diff = local[1];
    }
    diff -= local[2];
    switch (diff) {
    case 0:
        if (cnt == 3) Match_Result = 3;
        break;
    case 1:
        if (cnt == 3) Match_Result = 1;
        break;
    case 2:
        Match_Result = 1;
        break;
    case -2:
        Match_Result = 2;
        break;
    case -1:
        if (cnt == 3) Match_Result = 2;
        break;
    default:
        break;
    }
}
