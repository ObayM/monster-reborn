#include "../decomp.h"

GAME_FN(0x5bce00, CDECLCALL, uint32_t, sub_5bce00, (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4)) {
    int32_t i = (int32_t)CALL(Field_CountActiveBoth, 0x49c);
    uint32_t flags = (param_3 != 0) ? 1u : 0u;
    if (i > 0) {
        flags |= 4u;
    }
    if (param_4 != 0) {
        flags |= 8u;
    }
    flags |= 0x10u;
    return CALL(sub_5bcc70, param_1, 2u, param_2, flags);
}
