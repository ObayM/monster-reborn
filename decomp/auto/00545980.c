#include "../decomp.h"

/* registers the function at GlobalCleanup_545990 with the CRT exit-time handler list */
GAME_FN(0x545980, CDECLCALL, uint32_t, sub_545980, (void)) {
    return CALL(sub_5c387c, AT_GlobalCleanup_545990);
}
