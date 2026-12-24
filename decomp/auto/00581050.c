#include "../decomp.h"

/* validates whether a card entry at param_1 is allowed/active */
GAME_FN(0x581050, CDECLCALL, uint32_t, Card_ValidateEntry_581050, (void *param_1, int32_t param_2)) {
    uint32_t flags = *(uint16_t *)((uint8_t *)param_1 + 2);

    if ((flags & 0x3000u) != 0x2000u)
        return 1;

    if (param_2 != 0)
        return 0;

    if ((((uint8_t)flags ^ GAME_VAR(uint8_t, 0xa577fa)) & 1u) != 0)
        return 0;

    if ((GAME_VAR(uint8_t, 0xa577ec) & 1u) != 0)
        return 0;

    if (CALL_CDECL(0x570b40, flags & 1u) == 0)
        return 0;

    {
        uint32_t bit = *(uint8_t *)((uint8_t *)param_1 + 2) & 1u;
        if (CALL_CDECL(0x56a000, bit) == 0)
            return 0;
    }

    {
        uint32_t bit = *(uint8_t *)((uint8_t *)param_1 + 2) & 1u;
        if ((*(uint32_t *)(0x00a56430u + bit * 0xd44u) & 0x01000000u) == 0)
            return 0;
    }

    {
        uint32_t card_word = *(uint16_t *)param_1;
        uint32_t card_id = CALL_CDECL(0x4022e0, card_word);
        uint32_t bit = *(uint8_t *)((uint8_t *)param_1 + 2) & 1u;

        if (CALL_CDECL(0x5709d0, bit, card_id) == 0)
            return 0;
    }

    {
        uint32_t card_word = *(uint16_t *)param_1;
        uint32_t card_id = CALL_CDECL(0x4022e0, card_word);
        uint32_t bit = *(uint8_t *)((uint8_t *)param_1 + 2) & 1u;

        if (CALL_CDECL(0x599e30, bit, card_id, 0) == 0)
            return 0;
    }

    return 1;
}
