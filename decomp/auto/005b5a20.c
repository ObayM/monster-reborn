#include "../decomp.h"

/* Checks a resource query and a property value; returns 1 when the property is at least 0x514. */
GAME_FN(0x5b5a20, CDECLCALL, uint32_t, sub_5b5a20, (uint8_t *param)) {
    int32_t first;
    int32_t second;
    uint32_t flag;

    flag = param[2] & 1;
    first = (int32_t)CALL(SelectCard_5b0150, (uint32_t)param, flag, 0xffffffffu, 0u);
    if (first < 0)
        return 0;

    flag = param[2] & 1;
    second = (int32_t)CALL(Monster_Attack, flag, (uint32_t)first);
    if (second < 0x514)
        return 0;

    return 1;
}
