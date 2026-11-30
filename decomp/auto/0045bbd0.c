#include "../decomp.h"

/* iterate 8-byte entries in [begin, end); for each with a nonzero flag byte, call a cleanup on its pointer field */
GAME_FN(0x45bbd0, STDCALL, void, Range_CleanupEntries_45bbd0, (char *begin, char *end)) {
    for (; begin != end; begin += 8) {
        if (*begin != '\0') {
            CALL_CDECL(0x54a2d0, FIELD(uint32_t, begin, 4));
        }
    }
}
