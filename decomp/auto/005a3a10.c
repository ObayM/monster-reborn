#include "../types/duel.h"

GAME_FN(0x5a3a10, CDECLCALL, uint32_t, BattleStep_Next, (uint32_t attacker)) {
    uint32_t state = Battle_State;
    uint32_t defender = (state >> 1) & 1;
    uint32_t target_place = (state >> 0xb) & 7;

    if (CALL(Place_HasMark, defender, target_place, 0x4b1) != 0) {
        target_place = (Battle_State >> 0xb) & 7;
        CALL(Place_PostMarkDrop, defender, target_place, 0x4b1, 0);
        target_place = (Battle_State >> 0xb) & 7;
        if (PLACE_OF(defender, target_place)->defense) {
            uint16_t card = GAME_VAR(uint16_t, ADDR(Fighter2_Card) - (attacker << 4));
            CALL(Event_ShowEffect, defender, card, target_place);
            target_place = (Battle_State >> 0xb) & 7;
            CALL(Monster_SwitchPositionBy, defender, target_place, 0, 0, 0);
        }
    }
    CALL(Duel_ChangeFlag, 0, 0);

    uint8_t phase_byte = Duel_Phase;
    Duel_PhaseStep &= 0xff00u;
    GAME_VAR(uint16_t, ADDR(Duel_Phase)) = (uint16_t)(phase_byte | 0x100);
    return 0;
}
