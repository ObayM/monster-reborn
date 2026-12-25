#include "../decomp.h"

/* calls a setup routine then tail-calls the next one */
GAME_FN(0x48e9f0, CDECLCALL, uint32_t, sub_48e9f0, (void)) {
    CALL(sub_48ea00);
    return CALL(sub_48ea10);
}
