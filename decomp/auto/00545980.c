#include "../decomp.h"

/* registers the function at 0x545990 with the CRT exit-time handler list */
GAME_FN(0x545980, CDECLCALL, uint32_t, sub_545980, (void)) {
    return CALL_CDECL(0x5c387c, 0x545990);
}
