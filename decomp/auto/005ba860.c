#include "../decomp.h"

/* forwards two arguments to a helper with a leading and trailing zero */
GAME_FN(0x5ba860, CDECLCALL, void, sub_5ba860, (uint32_t a, uint32_t b)) {
    CALL_CDECL(0x5ba310, 0, a, b, 0);
}
