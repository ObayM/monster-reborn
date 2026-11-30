#include "../decomp.h"

/* registers a callback/label (address 0x54a410) with the handler at 0x5c387c */
GAME_FN(0x54a400, CDECLCALL, void, sub_54a400, (void)) {
    CALL_CDECL(0x5c387c, 0x54a410);
}
