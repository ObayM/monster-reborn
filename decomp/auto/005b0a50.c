#include "../decomp.h"

/* on the real field, that's why it's saved before */
GAME_FN(0x5b0a50, CDECLCALL, int32_t, Cpu_PlayOutBattles, (uint32_t player)) {
    uint32_t side = player & 1;
    uint32_t base = side * 0xd44;
    int32_t total = 0;

    Cpu_BattleLosses = Cpu_BattleLosses & 0xffc0;
    FIELD(uint16_t, ADDR(Player_Attacked), base) = 0;
    if (CALL(Player_CanBattle, player) == 0)
        return 0;
    if (CALL(Cpu_PickAttack, player) == 0)
        return 0;

    /* battle_losses counts lost attackers in its low three bits and beaten targets in the next three, each wrapping at 8 */
    do {
        uint32_t attack_info = GAME_VAR(uint32_t, ADDR(Cpu_Attack));
        uint32_t attack = Cpu_Attack;
        uint32_t attacker = (attack >> 4) & 7;
        FIELD(uint16_t, ADDR(Player_Attacked), base) |= (uint16_t)(1u << (attacker & 31));
        if (attack_info & 0x400) {          /* loses_attacker: the attacker is gone */
            uint32_t card_addr = ADDR(Place_Card) + attacker * 0x90 + base;
            GAME_VAR(uint32_t, card_addr) = GAME_VAR(uint32_t, card_addr) & 0xfffff000;
            uint8_t old_losses = GAME_VAR(uint8_t, ADDR(Cpu_BattleLosses));
            uint8_t flipped = (uint8_t)(old_losses + 1) ^ old_losses;
            Cpu_BattleLosses = Cpu_BattleLosses ^ (uint16_t)(flipped & 7);
        }
        if (attack_info & 0x800) {          /* beats_target: the target is gone */
            uint32_t target = (attack >> 7) & 7;
            uint32_t other_side = (0xffffffffu - player) & 1;
            uint32_t card_addr = ADDR(Place_Card) + target * 0x90 + other_side * 0xd44;
            GAME_VAR(uint32_t, card_addr) = GAME_VAR(uint32_t, card_addr) & 0xfffff000;
            uint8_t old_losses = GAME_VAR(uint8_t, ADDR(Cpu_BattleLosses));
            uint8_t flipped = (uint8_t)((old_losses & 0xf8) + 8) ^ old_losses;
            Cpu_BattleLosses = Cpu_BattleLosses ^ (uint16_t)(flipped & 0x38);
        }
        total += Cpu_AttackGain;
    } while (CALL(Cpu_PickAttack, player) != 0);
    return total;
}
