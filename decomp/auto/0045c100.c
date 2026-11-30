#include "../decomp.h"

/* registers a callback/exit handler at LAB_0045c110 with the runtime helper */
GAME_FN(0x45c100, CDECLCALL, void, sub_45c100, (void)) {
    CALL_CDECL(0x5c387c, 0x45c110);
}
