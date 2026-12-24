#include "../decomp.h"

/* static initializer: registers 0x4481f0 as an atexit/onexit callback */
GAME_FN(0x461470, CDECLCALL, void, sub_461470, (void)) {
    CALL_CDECL(0x5c387c, 0x4481f0);
}
