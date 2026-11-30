#include "../decomp.h"

/* registers a function pointer (0x4481f0) with a subsystem callback slot */
GAME_FN(0x5c1e14, CDECLCALL, void, sub_5c1e14, (void)) {
    CALL_CDECL(0x5c387c, 0x4481f0);
}
