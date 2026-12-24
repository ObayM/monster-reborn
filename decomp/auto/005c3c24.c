#include "../decomp.h"

/* static initializer: registers 0x19 as an atexit/onexit callback */
GAME_FN(0x5c3c24, CDECLCALL, void, sub_5c3c24, (void)) {
    CALL_CDECL(0x5c5f60, 0x19);
}
