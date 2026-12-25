#include "../types/duel.h"

/* asks whether Gale Dogra can be used: it costs 3000 life points and a monster in the fusion pile */
GAME_FN(0x57f970, CDECLCALL, uint32_t, CanUse_GaleDogra, (Effect *effect)) {
    uint32_t offset = (FIELD(uint8_t, effect, 2) & 1) * 0xd44u;

    uint16_t life = *(uint16_t *)((uint8_t *)&GAME_VAR(uint8_t, ADDR(Player_LifePoints)) + offset);
    if (life <= 0xbb8)
        return 0;

    /* the word holds the pile counts, the high byte is the fusion pile's */
    uint16_t pile_counts = *(uint16_t *)((uint8_t *)&GAME_VAR(uint8_t, ADDR(Player_LifePoints)) + offset + 6);
    return (pile_counts & 0xff00u) != 0;
}
