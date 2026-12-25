#include "../decomp.h"

/* calls two parameterless routines and returns the second's result */
GAME_FN(0x494210, CDECLCALL, uint32_t, sub_494210, (void)) {
    CALL(sub_494220);
    return CALL(sub_494230);
}
