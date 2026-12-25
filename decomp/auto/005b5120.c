#include "../types/duel.h"

/* whether the computer wants Change of Heart: it looks for a monster in its hand worth taking over */
GAME_FN(0x5b5120, CDECLCALL, uint32_t, Cpu_WantsChangeOfHeart, (Effect *effect)) {
    uint32_t player = FIELD(uint8_t, effect, 2) & 1;
    if ((int32_t)CALL(Field_CountTributesForSummon, 1 - player, 0xffffffff) <= 0)
        return 0;

    player = FIELD(uint8_t, effect, 2) & 1;
    uint32_t offset = player * 0xd44;
    if (GAME_VAR(uint32_t, ADDR(Player_State) + offset) & (1 << PLAYER_FLAG_NORMAL_SUMMONED))
        return 0;
    uint32_t hand_count = GAME_VAR(uint8_t, ADDR(Player_HandCount) + offset);
    if (hand_count == 0)
        return 0;

    uint32_t i = 0;
    for (;;) {
        uint32_t id = GAME_VAR(uint16_t, ADDR(Player_Hand) + offset + 4 * i) & 0xfff;

        if (CALL(Card_IsMonster, id) != 0) {
            if (CALL(Card_IsSpecialSummonOnly, id) == 0) {
                uint32_t level = CALL(Card_Level, id);
                if ((uint16_t)level > 4) {
                    if ((uint16_t)CALL(Card_Level, id) < 7)
                        return 1;
                    if (CALL(Field_CountMonsters, FIELD(uint8_t, effect, 2) & 1) != 0)
                        return 1;
                }
            }
        }

        player = FIELD(uint8_t, effect, 2) & 1;
        i++;
        offset = player * 0xd44;
        hand_count = GAME_VAR(uint8_t, ADDR(Player_HandCount) + offset);
        if (!((int32_t)i < (int32_t)hand_count))
            break;
    }
    return 0;
}
