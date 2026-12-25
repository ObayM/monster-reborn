#include "../decomp.h"

GAME_FN(0x5be9c0, CDECLCALL, void, FusionDeck_AddCard, (uint32_t param)) {
    uint32_t idx = param & 0xffff;
    uint16_t uVar1;
    uint32_t ret;

    CALL(sub_5be820, param);

    uVar1 = (&GAME_VAR(uint16_t, Trunk_Cards))[idx];

    ret = CALL(Card_GetLimit, param);

    if (((int32_t)((uVar1 >> 12) & 3) < (int32_t)ret) &&
        (GAME_VAR(uint16_t, Deck_FusionCount) < 0xf)) {
        uint16_t count = GAME_VAR(uint16_t, Deck_FusionCount);
        uint32_t v;

        (&GAME_VAR(uint16_t, Deck_Fusion))[count & 0xffff] = (uint16_t)param;
        GAME_VAR(uint16_t, Deck_FusionCount) = (uint16_t)(count + 1);

        v = ((uVar1 & 0xf000u) + 0x1000u) ^ uVar1;
        v = (v & 0x3000u) ^ uVar1;
        (&GAME_VAR(uint16_t, Trunk_Cards))[idx] = (uint16_t)v;
    }
}
