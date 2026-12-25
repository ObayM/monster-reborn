#include "../cards.h"

#define ATTACKER (GAME_VAR(uint32_t, Battle_State) >> 8 & 7)
#define NEXT_IS(step) (GAME_VAR(uint8_t, Duel_PhaseStep) = (step))

/* what some monsters ask for an attack: life points, another monster or a coin toss */
GAME_FN(0x5a1a00, CDECLCALL, uint32_t, BattleStep_AttackerPays, (uint32_t player))
{
    uint32_t id = ID(PLACE(player, ATTACKER));
    switch (GAME_VAR(uint8_t, Duel_PhaseStep)) {
    case 0:
        if (GAME_VAR(uint8_t, Battle_State) & 8) return 1;
        if (!CALL(Monster_CanAttack, player, ATTACKER, 1)) {
            send_message(player ? 0x8035 : 0x35, GAME_VAR(uint8_t, Battle_Places) & 7, 1, 0);
            GAME_VAR(uint8_t, Duel_BattleStep) = 1;
            return 0;
        }
        CALL(Battle_RememberTargets);
        GAME_VAR(uint8_t, Battle_State) |= 8;
        switch (KIND(id)) {
        case 0x16e:
            if (COMPUTER(player)) ANSWER = 0;
            else { SHOW(0x38); YES_OR_NO(7, 0); }
            NEXT_IS(200);
            return 0;
        case 0x226: CALL(Player_PayLife, player, 1000); return 1;
        case 0x2d6: case 0x2d7: case 0x2d8: case 0x2fe: CALL(Player_PayLife, player, 500); return 1;
        case 0x2e8: case 0x2f9:
            if (COMPUTER(player)) {
                int32_t given = CALL(Cpu_PickTribute, player, (GAME_VAR(uint8_t, Battle_Places) & 7) << 8 | (player & 0xff), 0);
                if (given >= 0) { CALL(Place_Tribute, given & 0xff, given >> 8 & 0xff); return 1; }
                send_message(GAME_VAR(uint32_t, Battle_State) << 15 | 0x35, GAME_VAR(uint8_t, Battle_Places) & 7, 1, 0);
                NEXT_IS(0);
                GAME_VAR(uint8_t, Duel_BattleStep) = 1;
                return 0;
            }
            SHOW(0xe0);
            NEXT_IS(100);
            return 0;
        }
        return 1;
    case 100:
        if (CALL(Pick_ClickedOn, 0xf000f0)) {
            uint32_t i = GAME_VAR(uint32_t, Cursor_Index) + GAME_VAR(uint32_t, Cursor_Place), whose = GAME_VAR(uint32_t, Cursor_Player);
            if (!CALL(Place_CanTribute, player, whose, i) || whose == player && i == ATTACKER || !CALL(Pick_IsConfirmed)) return 0;
            CALL(Place_Tribute, whose, i);
            GAME_VAR(uint8_t, Duel_PhaseStep)++;
        }
        return 0;
    case 101: return !CALL(Battle_CheckTargets, player);
    case 200: {
        uint32_t thrown = CALL(Rand_Range, 2);
        send_message(player ? 0x80e0 : 0xe0, ANSWER, thrown, GAME_VAR(uint8_t, Battle_Places) & 7);
        if (thrown != ANSWER) {
            uint32_t half = CALL(Half_RoundDown, COUNT(player, 0));
            CALL(Player_PayLife, player, half);
        }
    }
    }
    return 1;
}
