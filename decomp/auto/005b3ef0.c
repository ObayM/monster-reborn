#include "../decomp.h"

/* shuffles 0..10, then makes two passes (toggling param_2 & 1) trying each shuffled value against a lookup */
GAME_FN(0x5b3ef0, CDECLCALL, uint32_t, sub_5b3ef0, (uint32_t param_1, uint32_t param_2)) {
    int32_t arr[11];
    int32_t i;
    uint32_t pass;
    uint32_t cur;

    for (i = 0; i < 11; i++) {
        arr[i] = i;
    }
    for (i = 10; i > 0; i--) {
        int32_t j = (int32_t)CALL_CDECL(0x5bddb0, (uint32_t)(i + 1));
        int32_t t = arr[i];
        arr[i] = arr[j];
        arr[j] = t;
    }

    cur = param_2;
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < 11; i++) {
            if (CALL_CDECL(0x59dc50, param_1, cur, (uint32_t)arr[i]) != 0) {
                CALL_CDECL(0x592a90, param_1, cur, (uint32_t)arr[i]);
                return 1;
            }
        }
        cur ^= 1;
    }
    return 0;
}
