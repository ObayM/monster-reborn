#include "../decomp.h"

/* calls one initializer then tail-calls another */
GAME_FN(0x494070, CDECLCALL, uint32_t, sub_494070, (void)) {
    CALL(sub_494080);
    return CALL(sub_494090);
}
