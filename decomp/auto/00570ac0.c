#include "../decomp.h"

GAME_FN(0x570ac0, CDECLCALL, uint32_t, sub_570ac0, (uint32_t param)) {
    if (CALL_CDECL(0x5699c0, 0x47f) != 0) {
        return CALL_CDECL(0x570a70, param);
    }
    return 1;
}
