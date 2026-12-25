#include "../types/events.h"

/* If the card at (side, place) carries a mark of this kind, posts that its link goes away. */
GAME_FN(0x574900, CDECLCALL, void, Place_PostMarkDrop,
        (uint32_t side, uint32_t place, uint32_t kind, uint32_t only_one)) {
    if (CALL(Place_HasMark, side, place, kind) == 0)
        return;
    uint32_t spot = ((place & 0xff) << 8) | (side & 0xff);
    uint32_t link = ((uint32_t)(only_one == 0) << 8) | LINK_MARK;
    uint32_t card = CALL(Card_FromKind, kind);
    uint32_t flags = (side != 0 ? 0x8000u : 0u) | EVENT_REMOVE_LINKS;
    CALL(Event_Post, flags, card, spot, link);
}
