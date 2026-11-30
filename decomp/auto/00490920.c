#include "../decomp.h"

/* registers a callback function pointer by passing it to 0x5c387c */
GAME_FN(0x490920, CDECLCALL, void, sub_490920, (void)) {
    CALL_CDECL(0x5c387c, 0x490930);
}
