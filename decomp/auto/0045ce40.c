#include "../decomp.h"

/* calls ObjectSet_Construct with two adjacent uninitialized stack bytes as output pointers */
GAME_FN(0x45ce40, CDECLCALL, uint32_t, ScreenObject_ConstructSet, (void)) {
    uint8_t buf[2];
    buf[0] = ORIG_STACK(uint8_t, 0x2);
    buf[1] = ORIG_STACK(uint8_t, 0x3);
    return CALL(ObjectSet_Construct, (void *)ADDR(ScreenObject_Set), &buf[1], &buf[0]);
}
