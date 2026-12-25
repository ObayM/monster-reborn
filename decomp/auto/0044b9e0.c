#include "../decomp.h"

GAME_FN(0x44b9e0, CDECLCALL, uint32_t, Match_AddResult, (uint32_t result)) {
    return CALL(Match_RecordResult, result);
}
