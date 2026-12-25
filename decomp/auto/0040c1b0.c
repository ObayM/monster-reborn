#include "../cards.h"

/* stores the id of the event's card kind in the card view and the card slot at the event's place */
GAME_FN(0x40c1b0, CDECLCALL, uint32_t, Command_SetCardId, (void)) {
    uint32_t player = PLAYER;
    uint32_t zone = ARG(1) & 0xff;
    uint32_t index = ARG(1) >> 8;
    uint16_t id = (uint16_t)CALL(Card_FromKind, ARG(2));

    uint32_t *view = (uint32_t *)CALL(CardViews_Get, player, zone, index);
    if (view != NULL) {
        uint32_t *vtbl = (uint32_t *)*view;
        CALL_THIS(vtbl[4], view, id);

        uint32_t *slot = (uint32_t *)CALL(Card_At, player, zone, index);
        *slot = (*slot & ~0xfffu) | (id & 0xfff);
    }

    END_COMMAND();
    return STATE;
}
