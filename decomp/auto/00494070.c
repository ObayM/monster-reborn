#include "../decomp.h"

/* calls one initializer then tail-calls another */
GAME_FN(0x494070, CDECLCALL, uint32_t, sub_494070, (void)) {
    CALL_CDECL(0x494080);
    return CALL_CDECL(0x494090);
}
