#include "../types/duel.h"

/* The computer wants Mr. Volcano when the player opposite the one named in the record has a face up monster with 1800 or more attack. */
GAME_FN(0x5b5290, CDECLCALL, uint32_t, Cpu_WantsMrVolcano, (uint8_t *param)) {
    uint32_t player = 1u - (uint32_t)(param[2] & 1u);

    for (uint32_t place = 0; place < 5; place++) {
        uint8_t *spot = (uint8_t *)&Place_Card + player * sizeof(Player) + place * sizeof(Place);

        if ((*(uint32_t *)spot & 0xfff) != 0 && (spot[6] & 2) != 0) {
            if ((int32_t)CALL(Monster_Attack, player, place) >= 0x708) return 1;
        }
    }
    return 0;
}
