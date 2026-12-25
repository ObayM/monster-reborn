#include "../decomp.h"

/* calls one init routine, then tail-jumps to another */
GAME_FN(0x565250, CDECLCALL, uint32_t, sub_565250, (void)) {
    CALL(sub_565260);
    return CALL(sub_565280);
}
