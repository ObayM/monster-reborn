#include "../decomp.h"

/* forwards to 0x569820 with a trailing -1 argument */
GAME_FN(0x5699a0, CDECLCALL, uint32_t, sub_5699a0, (uint32_t a, uint32_t b)) {
    return CALL_CDECL(0x569820, a, b, 0xffffffff);
}
