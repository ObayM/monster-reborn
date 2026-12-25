#include "../decomp.h"

/* checks both parameter table entries and, when valid, posts a paired event and notifies each partner */
GAME_FN(0x575800, CDECLCALL, uint32_t, Event_PostValidatedPair,
        (uint32_t param_1, uint32_t param_2, uint32_t param_3))
{
    uint32_t idx2 = (param_2 & 1u) * 0x351u + ((param_2 >> 8) & 0xffu) * 0x24u;
    if ((*(uint16_t *)(Place_Card + idx2 * 4u) & 0xfffu) == 0)
        return ((param_2 >> 8) & 0xffu) * 0x90u;

    uint32_t idx3 = (param_3 & 1u) * 0x351u + ((param_3 >> 8) & 0xffu) * 0x24u;
    if ((*(uint16_t *)(Place_Card + idx3 * 4u) & 0xfffu) == 0)
        return ((param_3 >> 8) & 0xffu) * 0x90u;

    CALL(Event_Post_5b9170,
               0x85u | (param_1 != 0 ? 0x8000u : 0u),
               param_2, param_3, 0);
    CALL(sub_575570, param_2, param_3);
    return CALL(sub_575570, param_3, param_2);
}
