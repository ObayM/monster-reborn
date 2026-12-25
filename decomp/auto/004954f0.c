#include "../decomp.h"

/* registers a callback pointer InitOnce_495500 with the game's registration routine */
GAME_FN(0x4954f0, CDECLCALL, uint32_t, sub_4954f0, (void)) {
    return CALL(sub_5c387c, AT_InitOnce_495500);
}
