#include "../decomp.h"

/* registers the function at 0x47b790 with some game subsystem */
GAME_FN(0x47b780, CDECLCALL, uint32_t, sub_47b780, (void)) {
    return CALL_CDECL(0x5c387c, 0x47b790);
}
