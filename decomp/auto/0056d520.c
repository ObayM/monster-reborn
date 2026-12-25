#include "../decomp.h"

GAME_FN(0x56d520, CDECLCALL, int32_t, Monster_CountAquaChorus, (uint32_t a, uint32_t b)) {
    int32_t r = (int32_t)CALL(Field_CountActiveBoth, 0x49a);
    if (r > 0) {
        int32_t s = (int32_t)CALL(Field_CountSameName, a, b);
        if (s > 0) {
            return r;
        }
    }
    return 0;
}
