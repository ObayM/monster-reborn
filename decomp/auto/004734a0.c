#include "../decomp.h"

/* constructs 2 elements of 0x10 bytes at 0x5f3348 using constructor RefStr_Release */
GAME_FN(0x4734a0, CDECLCALL, uint32_t, sub_4734a0, (void)) {
    return CALL(VectorDtorIterator_5c3c2d, 0x5f3348u, 0x10u, 2u, AT_RefStr_Release);
}
