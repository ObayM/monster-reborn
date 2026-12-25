#include "../types/duel.h"

/* needs a tribute, but not from the card's own spot */
GAME_FN(0x57f4c0, CDECLCALL, uint32_t, CanUse_ByTributingAnother, (Effect *effect, uint32_t unused, Effect *cause)) {
    if (cause) return 0;
    uint32_t player = effect->player;
    uint32_t spot = TABLE_SPOT(player, effect->place);
    return (int32_t)CALL(Field_CountTributes, player, spot) > 0;
}
