#include "../decomp.h"

/* Checks a slot's card state and card properties
, returning whether the conditions pass */
GAME_FN(0x582890, CDECLCALL, uint32_t, sub_582890, (uint8_t *param_1)) {
    uint32_t a;
    uint32_t cardPtr;
    uint32_t value;
    int32_t index;

    a = (uint32_t)(*(volatile uint8_t *)(param_1 + 2) & 1u);
    index = (int32_t)CALL(Player_FindMark, a, 0x53cu);

    a = (uint32_t)(*(volatile uint8_t *)(param_1 + 2) & 1u);
    if (CALL(Player_CanSpecialSummon, a) == 0) {
        return 0;
    }

    a = (uint32_t)(*(volatile uint8_t *)(param_1 + 2) & 1u);
    if (CALL(Field_CountFreeZones, a) == 0) {
        return 0;
    }

    if (index < 0) {
        return 0;
    }

    a = (uint32_t)(*(volatile uint8_t *)(param_1 + 2) & 1u);
    value = CALL(Card_FindLocation,
                       (uint32_t)*(volatile uint8_t *)(uintptr_t)(
                           0x00a563f1u + (uint32_t)index * 2u + a * 0xd44u));

    {
        uint32_t low = value & 0xffu;
        uint32_t mid = (value >> 8) & 0xffu;
        uint32_t high = value >> 16;

        cardPtr = CALL(Card_At, low, mid, high);

        if (mid != 0x0eu) {
            return 0;
        }
    }

    {
        uint32_t cardId = (uint32_t)*(volatile uint16_t *)(uintptr_t)cardPtr & 0xfffu;

        if (CALL(Card_IsMonster, cardId) == 0) {
            return 0;
        }
    }

    if (CALL(Card_CanBeRevived, cardPtr) == 0) {
        return 0;
    }

    {
        uint32_t cardId = (uint32_t)*(volatile uint16_t *)(uintptr_t)cardPtr & 0xfffu;

        if (CALL(Card_IsToon, cardId) == 0) {
            return 1;
        }
    }

    a = (uint32_t)(*(volatile uint8_t *)(param_1 + 2) & 1u);
    if (CALL(Player_HasToonWorld, a) == 0) {
        return 0;
    }

    return 1;
}
