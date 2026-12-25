#include "../decomp.h"

/* checks whether a field/state derived from byte 0x2 of the object exceeds 0x513 */
GAME_FN(0x5b5a60, CDECLCALL, uint32_t, sub_5b5a60, (uint8_t *p)) {
    int32_t r1 = (int32_t)CALL(SelectCard_5b0150, p, 1 - (p[2] & 1), 0xffffffffu, 0);
    if (r1 < 0)
        return 0;

    int32_t r2 = (int32_t)CALL(Monster_Attack, 1 - (p[2] & 1), (uint32_t)r1);
    if (r2 >= 0x514)
        return 1;
    return 0;
}
