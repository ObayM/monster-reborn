#include "../types/duel.h"

/* wants it for an opponent monster in attack position that our best monster would beat */
GAME_FN(0x5b4d40, CDECLCALL, uint32_t, Cpu_WantsMesmericControl, (Effect *effect)) {
    uint32_t player = FIELD(volatile uint8_t, effect, 2) & 1u;
    if (CALL(Player_HasMark, 1u - player, KIND_MESMERIC_CONTROL) != 0) {
        return 0;
    }

    player = FIELD(volatile uint8_t, effect, 2) & 1u;
    uint32_t best_stat = CALL(Cpu_GetBestStat, player, player, 0xffffffffu, 1, 0);

    uint32_t place = 0;
    uint32_t place_offset = 0;
    do {
        player = FIELD(volatile uint8_t, effect, 2) & 1u;
        uint32_t opponent = (0u - player - 1u) & 1u;
        uint32_t offset = place_offset + opponent * 0xd44u;

        if ((*(uint32_t *)(ADDR(Place_Card) + offset) & 0xfff) != 0 &&
            (*(uint8_t *)(ADDR(Place_Flags) + offset) & 1u) == 0) {
            if ((int32_t)CALL(Monster_Attack, opponent, place) < (int32_t)best_stat) {
                return 1;
            }
        }

        place_offset += 0x90u;
        place++;
    } while (place_offset < 0x2d0u);

    return 0;
}
