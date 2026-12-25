#include "../cards.h"

/* adds delta to a player's life points, kept within 0 to 65535 */
GAME_FN(0x573fb0, CDECLCALL, void, Player_ChangeLife, (uint32_t player, int32_t delta)) {
    uint16_t *life = &GAME_VAR(uint16_t, ADDR(Player_LifePoints) + (player & 1) * SIDE);
    int32_t value = (int32_t)*life + delta;
    if (delta >= 0) {
        if (value > 0xffff) value = 0xffff;
    } else if (value < 0) {
        value = 0;
    }
    *life = (uint16_t)value;
}
