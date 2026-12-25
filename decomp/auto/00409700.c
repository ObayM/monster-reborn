#include "../decomp.h"

/* EVENT_PUT_ON_FIELD: takes the card the event names out of its pile and lays it on the table */
GAME_FN(0x409700, CDECLCALL, void, Command_PutOnField, (void)) {
    uint32_t pile_card = (uint32_t)Event_Arg1;      /* player | place << 1 | serial << 8 of a card in a pile */
    uint32_t zone = (pile_card >> 1) & 0x7f;
    uint32_t serial = pile_card >> 8;
    uint32_t player = pile_card & 1;

    uint32_t found = CALL(Card_FindLocation, serial);
    uint16_t to = (uint16_t)(found >> 16);          /* first its index in the pile, then the spot it goes to */

    uint32_t target = Event_Arg2 & 0xffff;          /* the player and place to put it on */
    uint32_t to_player = target & 1;
    uint32_t zone_extra = target >> 8;
    uint32_t to_zone = (target >> 1) & 0x7f;

    uint16_t how = (uint16_t)Event_Arg3;            /* face up in the low byte, defense in the high one */
    uint32_t face_up = how & 0xff;
    uint32_t defense = (how >> 8) & 0xff;

    uint32_t step = Command_State & 0x7f;

    if (step == 0) {
        uint32_t moving = CALL(CardViews_AnyMoving, Duel_CardViews);
        if ((moving & 0xff) == 0) {
            uint32_t card = CALL(Card_At, player, zone, (uint32_t)to);
            uint32_t word = *(uint32_t *)card;
            word &= 0xff1fffff;
            *(uint32_t *)card = word;
            CALL(Card_Copy, ADDR(Moving_Card), card);        /* Moving_Card: &Moving_Card */

            uint32_t base = ((((to & 0xff) << 5) | (zone & 0x1f)) << 1);
            uint32_t player_bit = player;
            player_bit ^= (zone & 0xff);
            player_bit &= 1;
            player_bit ^= zone;
            player_bit &= 0xc001;
            uint16_t from = (uint16_t)(base | player_bit);

            uint32_t is_defense = CALL(Card_IsInDefense,
                                     (uint32_t)(from & 1),
                                     (uint32_t)((from >> 1) & 0x1f),
                                     (uint32_t)((from >> 6) & 0xff));
            from = (uint16_t)((from & 0xbfff) | ((is_defense & 1) << 14));

            uint32_t is_face_up = CALL(Card_IsFaceUp,
                                     (uint32_t)(from & 1),
                                     (uint32_t)((from >> 1) & 0x1f),
                                     (uint32_t)((from >> 6) & 0xff));
            from = (uint16_t)((from & 0x7fff) | ((is_face_up & 1) << 15));

            uint32_t toggle = ((to_player ^ (to & 0xff)) & 1);
            to = (uint16_t)(to ^ toggle);

            uint32_t place_bits = (((zone_extra + to_zone) << 1) & 0x3e) ^ (to & 1);
            uint32_t face_bits = ((face_up << 1) | (defense & 1)) << 14;
            to = (uint16_t)((place_bits | face_bits) & 0xffff);

            CALL(Card_TakeAway,
                       (uint32_t)(from & 1),
                       (uint32_t)((from >> 1) & 0x1f),
                       (uint32_t)((from >> 6) & 0xff));

            uint32_t to32 = (uint32_t)to;
            CALL(Card_PutAt,
                       to32 & 1,
                       (to32 >> 1) & 0x1f,
                       (defense << 8) | face_up,
                       ADDR(Moving_Card));

            uint32_t kind = Moving_Card & 0xfff;
            CALL(Command_ShowCardMove, kind, (uint32_t)&from, (uint32_t)&to);

            uint32_t prev = Command_State;
            uint32_t bump = ((prev + 1) ^ prev) & 0x7f;
            Command_State = prev ^ bump;
        }
    } else if (step == 1) {
        uint32_t prev = Command_State;
        Command_State = prev & 0xffffbfff;
    }
}
