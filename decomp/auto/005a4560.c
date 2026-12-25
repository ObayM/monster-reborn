#include "../types/events.h"

/* Infinite Dismissal: at the end of the turn it destroys every face up monster of level 3 or less that was normal summoned this turn. */
GAME_FN(0x5a4560, CDECLCALL, uint32_t, EndPhase_InfiniteDismissal, (uint32_t player)) {
    if ((Duel_ListState & 0x7f00) != 0)
        return 1;
    if (CALL(Field_CountActiveBoth, KIND_INFINITE_DISMISSAL) == 0)
        return 1;

    /* one bit per monster place, 16 bits per player: the places to destroy */
    uint32_t mask = 0;
    for (uint32_t side = 0, bit = 0; bit < 0x20; side++, bit += 0x10) {
        /* the five monster places of this player, walked by bytes so the place size stays explicit */
        uint8_t *place_ptr = (uint8_t *)ADDR(Place_Card) + (side & 1) * 0xd44;
        for (int place = 0; place < 5; place++, place_ptr += 0x90) {
            if ((*(uint32_t *)place_ptr & 0xfff) == 0)
                continue;
            if ((place_ptr[6] & 2) == 0)            /* face up */
                continue;
            uint16_t level = (uint16_t)CALL(Card_Level, (uint32_t)*(uint16_t *)place_ptr & 0xfff);
            if (level > 3)
                continue;
            if ((*(uint32_t *)(place_ptr + 0x8c) & 0x10000) == 0)   /* normal summoned */
                continue;
            mask |= 1u << ((uint32_t)place + bit);
        }
    }
    if (mask == 0)
        return 1;

    /* the card of the player who doesn't own this turn's end destroys, otherwise the other one's does */
    uint32_t who = 1 - player;
    if (CALL(Field_CountActive, who, KIND_INFINITE_DISMISSAL) == 0)
        who = player;
    CALL(Event_Post, EVENT_OF(who, EVENT_SHOW_WORKING), KIND_INFINITE_DISMISSAL, 1, 0);
    uint32_t card = CALL(Card_FromKind, KIND_INFINITE_DISMISSAL) & 0xffff;
    CALL(Field_Destroy, who, card, mask);

    /* step the phase's list on to its next entry, bits 8 to 14 counting up and wrapping round */
    uint32_t state = Duel_ListState;
    GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)((((state & 0xff00) + 0x100) ^ state) & 0x7f00);
    return 0;
}
