#include "../decomp.h"

/* forwards two arguments to 0x56f6f0 with a trailing -1 flag */
GAME_FN(0x56f6d0, CDECLCALL, void, sub_56f6d0, (uint32_t a, uint32_t b)) {
    CALL_CDECL(0x56f6f0, a, b, 0xffffffff);
}
