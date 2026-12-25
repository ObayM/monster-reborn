#include "../cards.h"

/* Carries out EVENT_MOVE_CARD: step 0 takes the card the arguments name out of its pile, puts it down where
 * asked and shows the move; step 1 waits until the animation is over. If the source no longer holds the card,
 * the command just ends */
GAME_FN(0x408ee0, CDECLCALL, void, Command_MoveCard, (void)) {
    uint32_t source = Event_Arg1;               /* player | place << 1 | serial << 8 of the card to move */
    uint32_t from = (source >> 1) & 0x7f;       /* its place, later the packed from-spot for the animation */
    uint32_t from_player = source & 1;
    /* where Card_FindLocation found it: player | place << 8 | index << 16; its low word is reused below
     * for the packed to-spot */
    uint32_t where = CALL(Card_FindLocation, source >> 8);
    uint32_t from_index = where >> 16;
    uint32_t dest = Event_Arg2 & 0xffff;        /* player | place << 1 | index << 8 */
    uint32_t to_player = dest & 1;
    uint32_t to_index = dest >> 8;
    uint32_t how = Event_Arg3;                  /* how the card is put down */
    uint32_t to_place = (dest >> 1) & 0x7f;
    uint32_t step = Command_State & 0x7f;

    if (step == 0) {
        if ((uint8_t)CALL(CardViews_AnyMoving, Duel_CardViews) != 0)
            return;
        if ((where & 0xff) == from_player && ((where >> 8) & 0xff) == from) {
            uint32_t *card = (uint32_t *)CALL(Card_At, from_player, from, from_index);
            uint32_t word = *card;
            uint32_t updated = ((how & 1) << 22) | (word & 0xff1fffff);  /* how it lies, in spare bits */
            *card = updated;
            if (from == PLACE_HAND)
                *card = ((how & 0x30) << 15) | (updated & 0xffe7ffff);
            if ((int32_t)to_place >= PLACE_HAND && (int32_t)to_place <= PLACE_DECK)
                *card &= 0xffe7bfff;    /* back into a pile, so it was not summoned */
            CALL(Card_Copy, &Moving_Card, card);
            if (to_place == PLACE_HAND)
                to_index = PLAYER_OF(to_player)->hand_count;

            {
                uint32_t spot = ((((from_index & 0xff) << 5) | (from & 0x1f)) << 1)
                              | ((((from_player ^ from) & 1) ^ from) & 0xc001);
                from = (from & 0xffff0000) | (spot & 0xffff);
            }
            {
                uint32_t packed = from & 0xffff;
                uint32_t defense = CALL(Card_IsInDefense, packed & 1, (packed >> 1) & 0x1f, (packed >> 6) & 0xff);
                uint32_t spot = ((defense & 1) << 14) | (from & 0xbfff);
                from = (from & 0xffff0000) | (spot & 0xffff);
            }
            {
                uint32_t packed = from & 0xffff;
                uint32_t face_up = CALL(Card_IsFaceUp, packed & 1, (packed >> 1) & 0x1f, (packed >> 6) & 0xff);
                uint32_t spot = (face_up << 15) | (from & 0x7fff);
                from = (from & 0xffff0000) | (spot & 0xffff);
            }
            {
                uint32_t spot = ((((to_index & 0xff) << 5) | (to_place & 0x1f)) << 1)
                              | ((((to_player ^ where) & 1) ^ where) & 0xc001);
                where = (where & 0xffff0000) | (spot & 0xffff);
            }
            {
                uint32_t packed = from & 0xffff;
                CALL(Card_TakeAway, packed & 1, (packed >> 1) & 0x1f, from_index);
            }
            {
                uint32_t index;
                uint32_t packed;
                if (to_place == PLACE_BANISHED)
                    index = 0;
                else
                    index = (where >> 6) & 0xff;
                if (how & 0x80)
                    index = 0x80;       /* a random spot in the pile */
                packed = where & 0xffff;
                CALL(Card_PutAt, packed & 1, (packed >> 1) & 0x1f, index, &Moving_Card);
            }
            {
                uint32_t packed = where & 0xffff;
                uint32_t defense = CALL(Card_IsInDefense, packed & 1, (packed >> 1) & 0x1f, (packed >> 6) & 0xff);
                uint32_t spot = ((defense & 1) << 14) | (where & 0xbfff);
                where = (where & 0xffff0000) | (spot & 0xffff);
            }
            {
                uint32_t packed = where & 0xffff;
                uint32_t face_up = CALL(Card_IsFaceUp, packed & 1, (packed >> 1) & 0x1f, (packed >> 6) & 0xff);
                uint32_t spot = (face_up << 15) | (where & 0x7fff);
                where = (where & 0xffff0000) | (spot & 0xffff);
            }
            CALL(Command_ShowCardMove, Moving_Card & 0xfff, &from, &where);
            {
                uint32_t state = Command_State;
                Command_State = state ^ (((state + 1) ^ state) & 0x7f);
            }
            return;
        }
    } else {
        if (step != 1)
            return;
        if ((uint8_t)CALL(CardViews_AnyMoving, Duel_CardViews) != 0)
            return;
    }
    END_COMMAND();
}
