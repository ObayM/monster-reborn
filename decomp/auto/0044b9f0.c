#include "../decomp.h"

/* returns the global value at Match_Result */
GAME_FN(0x44b9f0, CDECLCALL, uint32_t, Match_GetResult, (void)) {
    return Match_Result;
}
