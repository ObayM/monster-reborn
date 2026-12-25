#include "../types/duel.h"

/* Dust Tornado: a spell or trap card of the other player, in a spell or field zone */
GAME_FN(0x57b4d0, CDECLCALL, uint32_t, Target_DustTornado, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    uint32_t flag = FIELD(uint8_t, effect, 2) & 1;

    if (flag != player && (int32_t)place >= 5 && (int32_t)place <= 10) {
        uint32_t side = player & 1;
        uint32_t index = place * 0x24 + side * 0x351;
        uint32_t value = ((uint32_t *)&Place_Card)[index];
        return (value & 0xfff) != 0;
    }
    return 0;
}
