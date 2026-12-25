#include "../decomp.h"

GAME_FN(0x575800, CDECLCALL, uint32_t, Field_SwapPlaces,
        (uint32_t param_1, uint32_t param_2, uint32_t param_3))
{
    uint32_t idx2 = (param_2 & 1u) * 0x351u + ((param_2 >> 8) & 0xffu) * 0x24u;
    if ((*(uint16_t *)(ADDR(Place_Card) + idx2 * 4u) & 0xfffu) == 0)
        return ((param_2 >> 8) & 0xffu) * 0x90u;

    uint32_t idx3 = (param_3 & 1u) * 0x351u + ((param_3 >> 8) & 0xffu) * 0x24u;
    if ((*(uint16_t *)(ADDR(Place_Card) + idx3 * 4u) & 0xfffu) == 0)
        return ((param_3 >> 8) & 0xffu) * 0x90u;

    CALL(Event_Post,
               0x85u | (param_1 != 0 ? 0x8000u : 0u),
               param_2, param_3, 0);
    CALL(Monster_ControlChanged, param_2, param_3);
    return CALL(Monster_ControlChanged, param_3, param_2);
}
