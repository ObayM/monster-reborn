#include "../decomp.h"

/* registers a callback/exit handler at LAB_0045c110 with the runtime helper */
GAME_FN(0x45c100, CDECLCALL, uint32_t, sub_45c100, (void)) {
    return CALL(sub_5c387c, AT_RegisterStaticArrayDtor_45c110);
}
