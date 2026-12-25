#include "../decomp.h"

/* builds and posts an event, then delegates to 0x5929f0 */
GAME_FN(0x592a90, CDECLCALL, uint32_t, sub_592a90,
        (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint8_t flag = *(uint8_t *)(param_1 + 2u);
    if (((GAME_VAR(uint8_t, Duel_Seats) ^ flag) & 1u) == 0u)
        CALL(Event_Dispatch, 1u);

    int32_t p3 = (int32_t)param_3;
    int32_t q = p3 / 5;
    int32_t r = p3 % 5;

    uint32_t arg3 = ((uint32_t)(uint8_t)r << 8) | (uint8_t)((uint32_t)q * 5u);

    uint16_t word = *(uint16_t *)(param_1 + 2u);
    uint32_t arg1 = ((uint32_t)q & 0xffff0000u) |
                    (((uint32_t)word << 15) & 0xffffu) | 8u;

    CALL(Event_Post_5b9170, arg1, param_2, arg3, 0u);
    return CALL(sub_5929f0, param_1, param_2, param_3);
}
