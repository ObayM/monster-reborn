#include "../decomp.h"

/* 0 while the match goes on, otherwise who won it */
GAME_FN(0x44b9f0, CDECLCALL, uint32_t, Match_GetResult, (void)) {
    return Match_Result;
}
