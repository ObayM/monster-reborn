#include "../decomp.h"

/* registers a callback at 0x542860 with the handler at 0x5c387c */
GAME_FN(0x542850, CDECLCALL, void, sub_542850, (void)) {
    CALL_CDECL(0x5c387c, (void *)0x542860);
}
