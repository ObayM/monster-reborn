#include "../decomp.h"

/* returns 1 if any entry in the 0x5dd0a8..0x5dd308 table matches the argument */
GAME_FN(0x5b3b50, CDECLCALL, uint32_t, Table_MatchAny_5b3b50, (uint32_t value)) {
    uint32_t entry = 0x5dd0a8;
    do {
        if (CALL_CDECL(0x5b3620, value, entry, 0) != 0) {
            return 1;
        }
        entry += 8;
    } while ((int32_t)entry < (int32_t)0x5dd308);
    return 0;
}
