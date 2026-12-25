#include "../decomp.h"

/* not a second copy of it */
GAME_FN(0x5b5ab0, CDECLCALL, uint32_t, Cpu_WantsOneEquip, (uint32_t a, uint32_t b)) {
    if (CALL(Cpu_HasNoCopyOut, a, b) != 0) {
        if (CALL(Cpu_WantsEquip, a, b) != 0) {
            return 1;
        }
    }
    return 0;
}
