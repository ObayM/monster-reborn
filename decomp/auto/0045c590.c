#include "../decomp.h"

/* position (x in eax, y in edx) of card param_2 in a side's hand */
GAME_FN(0x45c590, CDECLCALL, uint64_t, Hand_GetCardPos, (uint32_t param_1, int32_t param_2)) {
    uint32_t flag = (uint32_t)((~Duel_Seats) & 1u);
    uint32_t sel = (param_1 == flag) ? 1u : 0u;
    uint32_t idx = param_1 * 4u;
    int32_t value = GAME_VAR(int32_t, ADDR(Hand_Width) + idx);
    int32_t count = GAME_VAR(int32_t, ADDR(Hand_CardCount) + idx);
    int32_t signed_value;

    if (sel != 0)
        signed_value = value;
    else
        signed_value = (int32_t)(0u - (uint32_t)value);

    uint32_t result = GAME_VAR(uint32_t, ADDR(Place_HandPos) + sel * 8u) +
                      (uint32_t)(signed_value / 2);

    if (count > 1) {
        int32_t adjusted = param_2;
        if (sel != 0)
            adjusted = (int32_t)(0u - (uint32_t)adjusted);

        int32_t product = (int32_t)((uint32_t)value * (uint32_t)adjusted);
        int32_t divisor = count - 1;
        result += (uint32_t)(product / divisor);
    }

    return (uint64_t)GAME_VAR(uint32_t, 0x5db60c + sel * 8u) << 32 | result;
}
