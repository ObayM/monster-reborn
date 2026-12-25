#include "../decomp.h"

/* registers the function at InitGlobal_47b790 with some game subsystem */
GAME_FN(0x47b780, CDECLCALL, uint32_t, sub_47b780, (void)) {
    return CALL(sub_5c387c, AT_InitGlobal_47b790);
}
