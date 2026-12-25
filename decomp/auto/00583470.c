#include "../cards.h"

/* also gives the place of target number index */
GAME_FN(0x583470, CDECLCALL, int32_t, Effect_TargetIsThere, (Effect *effect, int32_t index, uint32_t *out)) {
    uint16_t target = effect->targets[index];
    uint8_t low = (uint8_t)target;
    uint32_t place = (uint32_t)(low >> 4);
    uint32_t player = (uint32_t)(low & 0x0f);
    uint32_t serial = (uint32_t)(target >> 8);

    if (out != 0) {
        *out = (place << 8) | player;
    }

    if (index >= (int32_t)effect->target_count) {
        return 0;
    }

    /* the card's word at PLAYERS[player & 1].places[place].card: 0x90 bytes a place, 0xd44 a player */
    uint32_t offset = place * 0x24u + (player & 1u) * 0x351u;
    uint32_t word = FIELD(uint32_t, (void *)ADDR(Place_Card), offset * 4u);

    if ((word & 0xfffu) == 0) {
        return 0;
    }

    uint32_t found = ((word >> 12) & 1u) + ((word >> 24) & 0x7fu) * 2u;
    return found == serial ? 1 : 0;
}
