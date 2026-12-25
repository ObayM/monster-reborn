#include "../cards.h"

/* a side of the battle: 0 flags (0x20 in defense), 2 the card, 4 attack, 8 defense, 12 damage to its player */
#define FIGHTER(player) (ADDR(Battle_Fighters) + (player) * 0x10)
#define OTHER_FIGHTER(player) (ADDR(Battle_Fighters) + 0x10 - (player) * 0x10)
#define FLAGS(fighter) GAME_VAR(uint8_t, fighter)
#define DAMAGE(fighter) GAME_VAR(uint32_t, (fighter) + 12)

static uint32_t summary(uint32_t fighter)
{
    uint32_t flags = FLAGS(fighter);
    return (flags >> 6) << 3 | (DAMAGE(fighter) != 0) << 2 | (flags >> 4 & 1) << 1 | (flags >> 5 & 1);
}

/* Works out a battle's stats and result, then reports the damage and who leaves the table. */
GAME_FN(0x5a2740, CDECLCALL, uint32_t, BattleStep_Calculate, (uint32_t player))
{
    switch (DUEL.battle_substep) {
    case 0:
        send_message(Battle_State << 15 | EVENT_CALCULATE_BATTLE,
            GAME_VAR(uint16_t, FIGHTER(0) + 2), GAME_VAR(uint16_t, FIGHTER(1) + 2), 0);
        CALL(Battle_CalcStats, 1);
        if (!(GAME_VAR(uint8_t, ADDR(Battle_State)) & 0x40)) {
            uint32_t other_fighter = OTHER_FIGHTER(player);
            uint32_t opposing_value = GAME_VAR(uint16_t, other_fighter + (FLAGS(other_fighter) & 0x20 ? 8 : 4));
            CALL(Trigger_Post, TURN_OF, 0xd,
                opposing_value << 16 | GAME_VAR(uint16_t, FIGHTER(player) + 4));
        }
        break;
    case 1:
        CALL(Battle_CalcResult, 1);
        break;
    case 2: {
        uint32_t damage0 = DAMAGE(FIGHTER(0)), damage1 = DAMAGE(FIGHTER(1));
        if (damage0 > 0xffff) damage0 = 0xffff;
        if (damage1 > 0xffff) damage1 = 0xffff;
        send_message(Battle_State << 15 | EVENT_SHOW_BATTLE, damage0, damage1,
            summary(FIGHTER(1)) << 8 | summary(FIGHTER(0)));
        break;
    }
    case 3: {
        uint32_t state = Battle_State;
        if (FLAGS(FIGHTER(state & 1)) & 0x10)
            send_message(state << 15 | EVENT_FIGHTER_LEAVES, state >> 8 & 7, 0, 0);
        state = Battle_State;
        if (FLAGS(OTHER_FIGHTER(state & 1)) & 0x10)
            send_message((state & 2) << 14 | EVENT_FIGHTER_LEAVES, state >> 11 & 7, 1, 0);
    }
    default:
        return 1;
    }
    DUEL.battle_substep++;
    return 0;
}
