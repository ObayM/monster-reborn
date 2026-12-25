#include "../cards.h"

/* Takes the attacker's card: shows it move, then drops its links, copies its place into the
 * battle record and clears the place */
GAME_FN(0x405020, CDECLCALL, void, Command_TakeAttacker, (void)) {
    uint32_t state = Command_State & 0x7fu;
    uint32_t player = (Event_Current & 0xffffu) >> 15;
    uint32_t battle_slot = Event_Arg2 & 0xffffu;
    uint32_t place = Event_Arg1;

    if (state == 0) {
        uint32_t offset = place * 0x90u + player * 0xd44u;
        uint16_t to_spot[2];
        uint16_t from_spot[2];
        /* a stack slot nothing ever wrote: the value is whatever an earlier call left there */
        uint32_t leftover = ORIG_STACK(uint32_t, 0xc);
        uint32_t packed = ((leftover & 0xffc0u) ^ player) | (((place & 0x1fu) | 0x1fe0u) << 1);
        uint32_t flags = *(uint8_t *)(ADDR(Place_Flags) + offset);
        uint32_t place_low = place & 0xffu;
        uint32_t from = (((((flags << 8) | place_low) << 6) | player) & 0xffffu);

        from_spot[0] = (uint16_t)from;
        to_spot[0] = (uint16_t)packed;
        /* keep the place's defense and face-up bits, take the rest from packed */
        to_spot[0] = (uint16_t)((((uint32_t)to_spot[0] ^ (uint32_t)from_spot[0]) & 0x3fffu) ^ (uint32_t)from_spot[0]);

        uint32_t card_id = *(uint16_t *)(ADDR(Place_Card) + offset) & 0xfff;
        CALL(CardAnim_MoveToPlace, card_id, from_spot, to_spot);

        /* NEXT_STEP(), written so Command_State is read only once */
        uint32_t next = Command_State;
        next ^= ((next + 1u) ^ next) & 0x7fu;
        Command_State = next;
    } else if (state == 1) {
        CALL(Place_DropLinks, player, place);

        uint32_t offset = place * 0x90u + player * 0xd44u;
        uint8_t *source = (uint8_t *)(ADDR(Place_Card) + offset);
        uint8_t *target = (uint8_t *)(ADDR(Battle_AttackerCard) + battle_slot * 0x90u);

        CALL(MemCopy, target, source, 0x90);
        CALL(MemZero, source, 0x90);

        Place_Leaving &= ~(1u << (((player << 4) + place) & 0x1fu));
        END_COMMAND();
    }
}
