#include "../decomp.h"

/* calls two parameterless routines and returns the second's result */
GAME_FN(0x494210, CDECLCALL, uint32_t, sub_494210, (void)) {
    CALL_CDECL(0x494220);
    return CALL_CDECL(0x494230);
}
