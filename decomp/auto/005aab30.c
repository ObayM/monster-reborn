#include "../decomp.h"

/* tries slots 0..4 until a helper accepts one; returns 1 if already valid or one is accepted, else 0 */
GAME_FN(0x5aab30, CDECLCALL, uint32_t, sub_5aab30, (uint32_t a, int32_t flag)) {
    int32_t i;
    if ((int32_t)CALL(sub_56a030, a) >= 0) {
        return 1;
    }
    i = 0;
    do {
        uint32_t r;
        if (flag != 0) {
            r = CALL(sub_56a140, a, a, i);
        } else {
            r = CALL(sub_56a0d0, a, a, i);
        }
        if (r != 0 && CALL(sub_569e10, a, i) != 0) {
            return 1;
        }
        i++;
    } while (i <= 4);
    return 0;
}
