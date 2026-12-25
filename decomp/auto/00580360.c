#include "../types/duel.h"

/* The Flute needs a free monster zone, a normal-summonable monster in hand and Lord of D. on the table */
GAME_FN(0x580360, CDECLCALL, uint32_t, CanUse_FluteOfSummoningDragon, (Effect *effect)) {
    uint32_t player = FIELD(volatile uint8_t, effect, 2) & 1;
    if (CALL(Field_CountFreeZones, player) == 0)
        return 0;

    player = FIELD(volatile uint8_t, effect, 2) & 1;
    if (CALL(Player_CanSpecialSummon, player) == 0)
        return 0;

    if ((int32_t)CALL(Field_CountActiveBoth, KIND_LORD_OF_D) <= 0)
        return 0;

    player = FIELD(volatile uint8_t, effect, 2) & 1;
    uint32_t hand_count = GAME_VAR(volatile uint8_t, ADDR(Player_HandCount) + 0xd44 * player);
    if (hand_count == 0)
        return 0;

    uint32_t index = 0;
    for (;;) {
        player = FIELD(volatile uint8_t, effect, 2) & 1;
        uint32_t kind = GAME_VAR(volatile uint16_t, ADDR(Player_Hand) + 4 * (index + 0x351 * player)) & 0xfff;
        if ((CALL(Card_Type, kind) & 0xffff) == 1 && CALL(Card_IsSpecialSummonOnly, kind) == 0)
            return 1;
        index++;
        player = FIELD(volatile uint8_t, effect, 2) & 1;
        hand_count = GAME_VAR(volatile uint8_t, ADDR(Player_HandCount) + 0xd44 * player);
        if ((int32_t)index >= (int32_t)hand_count)
            break;
    }
    return 0;
}
