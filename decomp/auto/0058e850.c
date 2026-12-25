#include "../types/duel.h"

/* Makiu: its player takes no battle damage this turn, and any of the other player's face-up
 * monsters with defense no higher than the targeted one's attack is destroyed */
GAME_FN(0x58e850, CDECLCALL, uint32_t, Run_Makiu, (Effect *effect))
{
    uint32_t result = CALL(Player_ChangeFlag, effect->player, PLAYER_FLAG_NO_BATTLE, 1);
    if (effect->negated) return result & 0xffff0000u;

    uint32_t spot = 0;
    if ((int32_t)CALL(Effect_TargetIsThere, effect, 0, &spot) == 0) return 0;
    uint32_t player = spot & 0xff;
    uint32_t place = spot >> 8 & 0xff;
    if (CALL(Target_Makiu, effect, spot) == 0) return 0;

    uint32_t attack = CALL(Monster_Attack, player, place);
    uint32_t other = ~player & 1;
    uint32_t doomed = 0;
    uint8_t *place_flags = (uint8_t *)ADDR(Place_Flags) + other * 0xd44;
    for (int32_t i = 0; i < 5; i++) {
        if ((FIELD(uint32_t, place_flags, -6) & 0xfff) != 0 && (FIELD(uint8_t, place_flags, 0) & 2) != 0) {
            uint32_t defense = CALL(Monster_Defense, 1 - player, (uint32_t)i);
            if ((int32_t)defense <= (int32_t)attack)
                doomed |= 1u << (((uint32_t)i - (player << 4) + 0x10) & 31);
        }
        place_flags += 0x90;
    }
    uint32_t destroyed = CALL(Field_DestroyBy, effect, doomed);
    return destroyed & 0xffff0000u;
}
