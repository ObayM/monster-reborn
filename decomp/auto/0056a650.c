#include "../decomp.h"

/* dispatches to one of two helpers depending on a flag */
GAME_FN(0x56a650, CDECLCALL, void, sub_56a650, (uint32_t a, uint32_t b, uint32_t flag)) {
    if (flag != 0) {
        CALL(sub_56a600, a, b);
        return;
    }
    CALL(sub_56a570, a, b);
}
