#include "../cards.h"

/* what some monsters ask for an attack: life points, another monster or a coin toss */
GAME_FN(0x5a1a00, CDECLCALL, uint32_t, BattleStep_AttackerPays, (uint32_t player))
{
    uint32_t id = ID(PLACE(player, Battle_State >> 8 & 7));
    switch (DUEL.battle_substep) {
    case 0:
        if (GAME_VAR(uint8_t, ADDR(Battle_State)) & 8) return 1;
        if (!CALL(Monster_CanAttack, player, Battle_State >> 8 & 7, 1)) {
            send_message(EVENT_OF(player, EVENT_MARK_ATTACKED), Battle_Places & 7, 1, 0);
            DUEL.phase.battle_step = BATTLE_STEP_PICK_ATTACKER;
            return 0;
        }
        CALL(Battle_RememberTargets);
        GAME_VAR(uint8_t, ADDR(Battle_State)) |= 8;
        switch (KIND(id)) {
        case 0x16e:
            if (COMPUTER(player)) ANSWER = 0;
            else {
                SHOW(0x38);
                YES_OR_NO(7, 0);
            }
            DUEL.battle_substep = 200;
            return 0;
        case 0x226:
            CALL(Player_PayLife, player, 1000);
            return 1;
        case 0x2d6:
        case 0x2d7:
        case 0x2d8:
        case 0x2fe:
            CALL(Player_PayLife, player, 500);
            return 1;
        case 0x2e8:
        case 0x2f9:
            if (COMPUTER(player)) {
                int32_t given = CALL(Cpu_PickTribute, player, (Battle_Places & 7) << 8 | (player & 0xff), 0);
                if (given >= 0) {
                    CALL(Place_Tribute, given & 0xff, given >> 8 & 0xff);
                    return 1;
                }
                send_message(Battle_State << 15 | 0x35, Battle_Places & 7, 1, 0);
                DUEL.battle_substep = 0;
                DUEL.phase.battle_step = BATTLE_STEP_PICK_ATTACKER;
                return 0;
            }
            SHOW(0xe0);
            DUEL.battle_substep = 100;
            return 0;
        }
        return 1;
    case 100:
        if (CALL(Pick_ClickedOn, 0xf000f0)) {
            uint32_t i = Cursor_Index + Cursor_Place;
            uint32_t whose = Cursor_Player;
            if (!CALL(Place_CanTribute, player, whose, i)
                || (whose == player && i == (Battle_State >> 8 & 7))
                || !CALL(Pick_IsConfirmed)) return 0;
            CALL(Place_Tribute, whose, i);
            DUEL.battle_substep++;
        }
        return 0;
    case 101:
        return !CALL(Battle_CheckTargets, player);
    case 200: {
        uint32_t thrown = CALL(Rand_Range, 2);
        send_message(EVENT_OF(player, EVENT_TOSS_COIN), ANSWER, thrown, Battle_Places & 7);
        if (thrown != ANSWER) {
            uint32_t half = CALL(Half_RoundDown, COUNT(player, 0));
            CALL(Player_PayLife, player, half);
        }
        break;
    }
    }
    return 1;
}
