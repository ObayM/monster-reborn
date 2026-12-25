#include "../decomp.h"

GAME_FN(0x5be9c0, CDECLCALL, void, FusionDeck_AddCard, (uint32_t param)) {
    uint32_t idx = param & 0xffff;
    uint16_t uVar1;
    uint32_t ret;

    CALL(Trunk_BeforeAdd, param);

    uVar1 = (&Trunk_Cards)[idx];

    ret = CALL(Card_GetLimit, param);

    if (((int32_t)((uVar1 >> 12) & 3) < (int32_t)ret) &&
        (Deck_FusionCount < 0xf)) {
        uint16_t count = Deck_FusionCount;
        uint32_t v;

        (&Deck_Fusion)[count & 0xffff] = (uint16_t)param;
        Deck_FusionCount = (uint16_t)(count + 1);

        v = ((uVar1 & 0xf000u) + 0x1000u) ^ uVar1;
        v = (v & 0x3000u) ^ uVar1;
        (&Trunk_Cards)[idx] = (uint16_t)v;
    }
}
