#include "../decomp.h"

/* is there a monster in this place, and is it standing in attack position */
static int Slot_IsAttackPosition(uint32_t player, uint32_t place)
{
    uint32_t off = player * 0xd44u + place * 0x90u;

    if ((FIELD(uint32_t, (uint8_t *)ADDR(Place_Card), off) & 0xfffu) == 0)
        return 0;
    if ((FIELD(uint8_t, (uint8_t *)ADDR(Place_Flags), off) & 1u) != 0)
        return 0;
    return 1;
}

/* wants Enemy Controller to turn an enemy attacker into defense position when its defense is weaker than the best attack */
GAME_FN(0x5b5720, CDECLCALL, uint32_t, Cpu_WantsEnemyController, (uint8_t *param)) {
    uint32_t player = param[2] & 1u;
    int32_t count = (int32_t)CALL(Field_CountMonsters, 1u - player);

    if (count > 0) {
        int32_t best = 0;
        uint32_t place;

        for (place = 0; place < 5; ++place) {
            player = param[2] & 1u;
            if (Slot_IsAttackPosition(player, place)) {
                int32_t attack = (int32_t)CALL(Monster_Attack, player, place);
                if (best <= attack) {
                    uint32_t attacker = param[2] & 1u;
                    best = (int32_t)CALL(Monster_Attack, attacker, place);
                }
            }
        }

        for (place = 0; place < 5; ++place) {
            uint8_t *stats = (uint8_t *)guest_frame() + 0x10;
            uint32_t side = param[2] & 1u;
            uint32_t other = 1u - side;

            if (Slot_IsAttackPosition(other, place)) {
                CALL(Monster_CalcStats, other, place, stats);
                if ((int32_t)FIELD(uint32_t, stats, 4) >= best && (int32_t)FIELD(uint32_t, stats, 8) < best)
                    return 1u;
            }
        }
    }

    return 0u;
}
