#include "../decomp.h"

/* static initializer: registers a shutdown/cleanup routine at 0x540d70 with the C runtime */
GAME_FN(0x540d60, CDECLCALL, void, sub_540d60, (void)) {
    CALL_CDECL(0x5c387c, (void *)0x540d70);
}
