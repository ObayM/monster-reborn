#include "../types/duel.h"

/* The Brain Crusher marked on its player may be special summoned back out of the graveyard; as a toon it also needs Toon World */
GAME_FN(0x582890, CDECLCALL, uint32_t, CanUse_BrainCrusher, (Effect *effect)) {
    uint32_t player;
    uint32_t card;
    uint32_t found;
    int32_t index;

    player = FIELD(volatile uint8_t, effect, 2) & 1u;
    index = (int32_t)CALL(Player_FindMark, player, KIND_BRAIN_CRUSHER);

    player = FIELD(volatile uint8_t, effect, 2) & 1u;
    if (CALL(Player_CanSpecialSummon, player) == 0) {
        return 0;
    }

    player = FIELD(volatile uint8_t, effect, 2) & 1u;
    if (CALL(Field_CountFreeZones, player) == 0) {
        return 0;
    }

    if (index < 0) {
        return 0;
    }

    player = FIELD(volatile uint8_t, effect, 2) & 1u;
    found = CALL(Card_FindLocation,
                 (uint32_t)*(volatile uint8_t *)(uintptr_t)(
                     ADDR(Player_MarkValue) + (uint32_t)index * 2u + player * 0xd44u));

    {
        uint32_t spotPlayer = found & 0xffu;
        uint32_t spotPlace = (found >> 8) & 0xffu;
        uint32_t spotSerial = found >> 16;

        card = CALL(Card_At, spotPlayer, spotPlace, spotSerial);

        if (spotPlace != PLACE_GRAVE) {
            return 0;
        }
    }

    {
        uint32_t cardId = (uint32_t)*(volatile uint16_t *)(uintptr_t)card & 0xfffu;

        if (CALL(Card_IsMonster, cardId) == 0) {
            return 0;
        }
    }

    if (CALL(Card_CanBeRevived, card) == 0) {
        return 0;
    }

    {
        uint32_t cardId = (uint32_t)*(volatile uint16_t *)(uintptr_t)card & 0xfffu;

        if (CALL(Card_IsToon, cardId) == 0) {
            return 1;
        }
    }

    player = FIELD(volatile uint8_t, effect, 2) & 1u;
    if (CALL(Player_HasToonWorld, player) == 0) {
        return 0;
    }

    return 1;
}
