#include "../decomp.h"

/* moves the card named by EVENT_MOVE_CARD, keeping the position bits needed to show the move */
GAME_FN(0x409240, CDECLCALL, void, Command_TransferCard, (void)) {
    /* the spot left behind by the command that ran before this one */
    uint32_t old_spot = ORIG_STACK(uint32_t, 0x0c);
    uint32_t to_word = (uint32_t)GAME_VAR(uint16_t, ADDR(Event_Arg2));
    uint32_t from_word = (uint32_t)Event_Arg1;
    uint32_t how = (uint32_t)Event_Arg3;

    uint32_t to_player = to_word & 1u;
    uint32_t to_place = (to_word >> 1) & 0x7fu;
    uint32_t from_player = from_word & 1u;
    uint32_t from_place = (from_word >> 1) & 0x7fu;
    uint32_t place_sum = (from_word >> 8) + from_place;
    uint32_t from_index = from_word >> 8;
    uint32_t from_zone = from_place;
    if (place_sum <= 10u) {
        from_index = 0;
        from_zone = place_sum;
    }
    uint32_t initial_to_index = to_word >> 8;

    uint32_t state = Command_State;
    uint32_t mode = state & 0x7fu;
    if (mode != 0u) {
        if (mode == 1u) {
            Command_State = state & 0xffffbfffu;
        }
        return;
    }

    uint32_t how_bits = (((how >> 5) & 1u) << 1) | ((how >> 4) & 1u);
    uint32_t *card_ptr = (uint32_t *)CALL(Card_At, from_player, from_zone, from_index);
    uint32_t old_word = *card_ptr;
    uint32_t new_word = (((((how & 1u) << 3) | (how_bits & 3u)) << 19) |
                         (old_word & 0xff07ffffu));
    *card_ptr = new_word;

    /* a monster of its owner's going to the graveyard: unless it is a token, Last Will may answer */
    if (from_player == to_player && (int32_t)from_zone < 5 && to_place == 0xeu) {
        if ((how & 8u) == 0u) {
            uint32_t kind = (uint16_t)CALL(Card_Kind, new_word & 0xfffu);
            int not_token = (kind < 0x780u);
            if (!not_token) {
                kind = (uint16_t)CALL(Card_Kind, (*card_ptr) & 0xfffu);
                not_token = (kind > 0x783u);
            }
            if (not_token) {
                uint32_t *player_state = (uint32_t *)(ADDR(Player_State) + from_player * 0xd44u);
                *player_state = *player_state | 0x01000000u;
            }
        }
    }

    if (to_place >= 0xbu && to_place <= 0xdu) {
        *card_ptr = new_word & 0xffe7bfffu;
    }

    CALL(Card_Copy, (uint32_t *)ADDR(Moving_Card), card_ptr);

    uint32_t to_index = initial_to_index;
    switch (to_place) {
    case 0xbu:
        to_index = (uint32_t)*(uint8_t *)(ADDR(Player_HandCount) + to_player * 0xd44u);
        CALL(Player_SetFlag, to_player, 4, 1);
        break;
    case 0xcu:
        if (to_index != 0u) {
            to_index = ((uint32_t)*(uint16_t *)(ADDR(Player_GraveCount) + to_player * 0xd44u)) >> 8;
        }
        break;
    case 0xdu:
        if (to_index != 0u) {
            to_index = ((uint32_t)*(uint16_t *)(ADDR(Player_HandCount) + to_player * 0xd44u)) >> 8;
        }
        break;
    case 0xeu:
        if (to_index != 0u) {
            to_index = (uint32_t)*(uint8_t *)(ADDR(Player_GraveCount) + to_player * 0xd44u);
        }
        break;
    case 0xfu:
        if (to_index != 0u) {
            to_index = (uint32_t)*(uint8_t *)(ADDR(Player_BanishedCount) + to_player * 0xd44u);
        }
        break;
    }

    uint32_t from_bits = (((from_player ^ (uint8_t)old_spot) & 1u) ^ old_spot) & 0xc001u;
    uint32_t from_spot_base = (((from_index & 0xffu) << 5) | (from_zone & 0x1fu)) << 1;
    uint16_t from_spot = (uint16_t)(from_spot_base | from_bits);

    uint32_t result = CALL(Card_IsInDefense, from_spot & 1u, (from_spot >> 1) & 0x1fu,
                           (from_spot >> 6) & 0xffu);
    from_spot = (uint16_t)((from_spot & 0xbfffu) | ((result & 1u) << 14));

    result = CALL(Card_IsFaceUp, from_spot & 1u, (from_spot >> 1) & 0x1fu,
                  (from_spot >> 6) & 0xffu);
    from_spot = (uint16_t)((from_spot & 0x7fffu) | (result << 15));

    uint32_t to_spot_base = (((to_index & 0xffu) << 5) | (to_place & 0x1fu)) << 1;
    uint32_t to_bits = (((to_player ^ (from_index & 0xffu)) & 1u) ^ from_index) & 0xc001u;
    uint16_t to_spot = (uint16_t)(to_spot_base | to_bits);

    CALL(Card_TakeAway, from_spot & 1u, (from_spot >> 1) & 0x1fu,
         (from_spot >> 6) & 0xffu);

    uint32_t put_flags = (to_place == 0xfu) ? 0u : (((uint32_t)to_spot >> 6) & 0xffu);
    if ((how & 0x40u) != 0u) {
        uint8_t place_bits = (uint8_t)(((uint8_t)from_zone) << 2);
        uint8_t packed = (uint8_t)(((from_spot >> 14) & 1u) | place_bits);
        packed = (uint8_t)((packed << 1) | ((from_spot >> 15) & 1u));
        packed = (uint8_t)((packed << 1) | (from_player & 0xfu));
        put_flags = ((uint32_t)packed << 8) | 0x40u;
    }

    CALL(Card_PutAt, to_spot & 1u, (to_spot >> 1) & 0x1fu, put_flags,
         (uint32_t *)ADDR(Moving_Card));

    result = CALL(Card_IsInDefense, to_spot & 1u, (to_spot >> 1) & 0x1fu,
                  (to_spot >> 6) & 0xffu);
    to_spot = (uint16_t)((to_spot & 0xbfffu) | ((result & 1u) << 14));

    result = CALL(Card_IsFaceUp, to_spot & 1u, (to_spot >> 1) & 0x1fu,
                  (to_spot >> 6) & 0xffu);
    to_spot = (uint16_t)((to_spot & 0x7fffu) | (result << 15));

    CALL(Command_ShowCardMove, Moving_Card & 0xfffu, &from_spot, &to_spot);

    uint32_t end_state = Command_State;
    end_state = end_state ^ (((end_state + 1u) ^ end_state) & 0x7fu);
    Command_State = end_state;
}
