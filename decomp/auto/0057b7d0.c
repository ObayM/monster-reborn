#include "../types/duel.h"

/* Ancient Lamp: a monster of the other player that can be targeted and isn't the one already held */
GAME_FN(0x57b7d0, CDECLCALL, uint32_t, Target_AncientLamp, (Effect *effect, uint32_t spot)) {
    uint32_t side = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if (place >= 5)
        return 0;
    if ((FIELD(uint8_t, effect, 0x2) & 1) == side)
        return 0;

    uint32_t table_index = place * 0x24 + (side & 1) * 0x351;
    uint32_t card = (&Place_Card)[table_index];
    if ((card & 0xfff) == 0)
        return 0;
    if (CALL(Place_CanBeTargeted, side, place) == 0)
        return 0;

    return (uint16_t)spot != FIELD(uint16_t, effect, 0x10);
}
