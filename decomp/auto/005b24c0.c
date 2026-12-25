#include "../types/duel.h"

GAME_FN(0x5b24c0, CDECLCALL, uint32_t, Cpu_WantsTwoProngedAttack, (uint32_t plan)) {
    uint32_t best = 0;

    for (uint32_t place = 0; place < 5; place++) {
        uint32_t attack = CALL(Monster_Attack, FIELD(uint8_t, plan, 2) & 1, place);
        if ((int32_t)best <= (int32_t)attack)
            best = CALL(Monster_Attack, FIELD(uint8_t, plan, 2) & 1, place);
        uint32_t defense = CALL(Monster_Defense, FIELD(uint8_t, plan, 2) & 1, place);
        if ((int32_t)best <= (int32_t)defense)
            best = CALL(Monster_Defense, FIELD(uint8_t, plan, 2) & 1, place);
    }

    for (uint32_t place = 0; place < 5; place++) {
        uint32_t player = FIELD(uint8_t, plan, 2) & 1;
        if (PLACE_OF(1 - player, place)->face_up) {
            uint32_t attack = CALL(Monster_Attack, 1 - player, place);
            if ((int32_t)attack > (int32_t)best)
                return 1;
        }
    }
    return 0;
}
