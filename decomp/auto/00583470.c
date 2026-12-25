#include "../types/duel.h"

/* also gives the place of target number index */
GAME_FN(0x583470, CDECLCALL, int32_t, Effect_TargetIsThere, (Effect *effect, int32_t index, uint32_t *out)) {
    uint16_t target = effect->targets[index];
    uint32_t player = TARGET_PLAYER(target);
    uint32_t place = TARGET_PLACE(target);
    uint32_t serial = TARGET_SERIAL(target);

    if (out)
        *out = TABLE_SPOT(player, place);

    if (index >= (int32_t)effect->target_count)
        return 0;

    Card *card = &PLACE_OF(player, place)->card;
    if (card->id == 0)
        return 0;

    return Card_Serial(card->word) == serial;
}
