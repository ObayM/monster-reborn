#include "../types/duel.h"

/* EVENT_MOVE_PLACE_CARD: shows the card of one table place flying to its new one, then clears the place it left */
GAME_FN(0x408d30, CDECLCALL, void, Command_MovePlaceCard, (void)) {
    uint16_t from_args = Event_Arg1;
    uint32_t to_args = Event_Arg2;
    uint32_t from_spot = (uint32_t)(from_args & 0xff);
    uint32_t from_place = (uint32_t)((from_args >> 8) & 0xff);
    uint32_t to_spot = (uint32_t)(to_args & 0xff);
    uint32_t to_place = (uint32_t)((to_args >> 8) & 0xff);
    uint32_t state = Command_State;
    uint32_t step = state & 0x7f;

    if (step == 0) {
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);
        return;
    }

    uint32_t from_player = from_spot & 1;
    uint32_t offset = 144u * from_place + 3396u * from_player;

    if (step == 1) {
        uint32_t *from = (uint32_t *)(uintptr_t)(ADDR(Place_Card) + offset);
        CALL(Card_Copy, &Moving_Card, from);

        /* where the card flies from, as the animation takes it: player, place, defense and face up in the top bits */
        uint16_t flags = *(uint16_t *)(uintptr_t)(ADDR(Place_Flags) + offset);
        uint32_t packed = (uint32_t)(uint16_t)((uint32_t)flags << 13);
        packed |= from_place & 0x1f;
        packed = (packed << 1) | from_player;
        uint16_t shown_from = (uint16_t)packed;

        /* the destination's facing bits come out of a stack slot this function never wrote */
        uint32_t stack_value = ORIG_STACK(uint32_t, 0x4);
        uint8_t stack_byte = (uint8_t)stack_value;

        uint32_t picked = to_spot;
        picked ^= stack_byte;
        picked &= 1;
        picked ^= stack_value;
        picked &= 0xc001;
        picked |= (to_place & 0x1f) << 1;
        uint16_t shown_to = (uint16_t)picked;

        /* the flight keeps the source's defense and face up bits on top of the destination's spot */
        uint32_t flight = (((uint32_t)shown_to ^ (uint32_t)shown_from) & 0x3fff) ^ (uint32_t)shown_from;
        uint16_t shown = (uint16_t)flight;
        if ((int32_t)to_place >= PLACE_SPELL) {
            shown = (uint16_t)(shown & 0xbfff);
        }
        if (to_place == PLACE_GRAVE || to_place == PLACE_BANISHED) {
            shown = (uint16_t)((shown & 0xc07f) | 0x8040);
        }

        uint32_t card = Moving_Card & 0xfff;
        CALL(Command_ShowCardMove, card, &shown_from, &shown);

        state = Command_State;
        state = state ^ (((state + 1) ^ state) & 0x7f);
        Command_State = state;
        return;
    }

    CALL(MemZero, (void *)(uintptr_t)(ADDR(Place_Card) + offset), 0x90u);
    state = Command_State & 0xffffbfff;
    Command_State = state;
}
