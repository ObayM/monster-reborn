#include "../types/duel.h"

static inline uint32_t Scapegoat_Player(const Effect *effect)
{
    return *(const volatile uint8_t *)((const uint8_t *)effect + 2) & 1;
}

/* Scapegoat: summons sheep tokens while there is room, then allows no other summon this turn */
GAME_FN(0x58e670, CDECLCALL, uint32_t, Run_Scapegoat, (Effect *effect)) {
    if (!effect->negated) {
        uint32_t step = *(volatile uint8_t *)&Ask_RunStep;
        if (step >= 0x7c && step <= 0x80) {
            if (step == 0x7c) {
                CALL(Trigger_Release);
                goto done;
            }
                if (step == 0x80) {
                    int32_t free_zones = CALL(Field_CountFreeZones, Scapegoat_Player(effect));
                    if (free_zones < 4)
                        return free_zones & 0xffff0000u;
                    if (CALL(Player_CanSpecialSummon, Scapegoat_Player(effect)) == 0)
                        return 0;
                    Place *self = &PLAYER_OF(Scapegoat_Player(effect))->places[PLACE_ITSELF];
                    if ((*(volatile uint32_t *)&self->state & 1 << PLAYER_FLAG_SUMMONED) != 0)
                        return 0;
                    CALL(Trigger_Hold);
                }
            if (CALL(Field_CountFreeZones, Scapegoat_Player(effect)) != 0) {
                uint32_t id = CALL(Card_FromKind, KIND_SHEEP_TOKEN);
                uint32_t player = Scapegoat_Player(effect);
                /* the token's card word, passed by address */
                *(uint32_t *)((uint8_t *)guest_frame() + 0x8) = (player << 12) | (id & 0xfff);
                CALL(Summon_Special, player, (uint8_t *)guest_frame() + 0x8, 1, 1, 1, 0, 0);
                return (uint32_t)*(volatile uint8_t *)&Ask_RunStep - 1;
            }
        }
    }

done:
    CALL(Player_ChangeFlag, Scapegoat_Player(effect), PLAYER_FLAG_NO_NORMAL_SUMMON, 1);
    return CALL(Player_ChangeFlag, Scapegoat_Player(effect), PLAYER_FLAG_NO_SPECIAL_SUMMON, 1) & 0xffff0000u;
}
