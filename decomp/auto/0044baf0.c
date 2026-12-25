#include "../decomp.h"

/* records a duel's outcome and settles the match once the duels are all in */
GAME_FN(0x44baf0, CDECLCALL, void, Match_RecordResult, (uint32_t result)) {
    int32_t tally[4];
    int32_t lead;
    uint8_t count;

    if (CALL(Duel_KeepsResult) == 0) {
        return;
    }
    FIELD(uint8_t, (uint8_t *)0x5f3257, Match_DuelCount) = (uint8_t)result;
    if ((int32_t)CALL(Duel_IsMatch) == 0) {
        Match_Result = result;
        return;
    }
    count = Match_DuelCount;
    tally[0] = 0;
    tally[1] = 0;
    tally[2] = 0;
    tally[3] = 0;
    lead = 0;
    if ((int32_t)count > 0) {
        int32_t i = 0;
        do {
            uint32_t entry = GAME_VAR(uint8_t, ADDR(Match_DuelResults) + i) & 3;
            tally[entry] = tally[entry] + 1;
            i++;
        } while (i < (int32_t)count);
        lead = tally[1];
    }
    lead -= tally[2];
    switch (lead) {
    case 0:
        if (count == 3) Match_Result = 3;
        break;
    case 1:
        if (count == 3) Match_Result = 1;
        break;
    case 2:
        Match_Result = 1;
        break;
    case -2:
        Match_Result = 2;
        break;
    case -1:
        if (count == 3) Match_Result = 2;
        break;
    }
}
