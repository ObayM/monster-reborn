#include "../types/cursor.h"

/* 1 hand, 2 face-down spells and traps, 4 face-up spells, 8 face-up traps, 0x10 face-down and
 * 0x20 face-up monsters, 0x40 attack, 0x80 defense position, the other player's 16 bits higher */
GAME_FN(0x5aa180, CDECLCALL, uint32_t, Place_MatchesMask, (uint32_t player, int32_t place, int32_t index, uint32_t mask)) {
    uint8_t *spot = (uint8_t *)mask;    /* placeholders, only used once the place itself is looked up */
    uint32_t type = mask;
    uint32_t side = player & 1;
    uint32_t shift;
    uint32_t hand_count;

    if (place < 10) {
        spot = (uint8_t *)(ADDR(Place_Card) + (uint32_t)(index + place) * 0x90 + side * 0xd44);
        type = CALL(Card_Type, (uint32_t)(*(uint16_t *)spot & 0xfff));
    }

    switch (place) {
    case PLACE_MONSTER: {
        int face_ok = 0, defense_ok = 0;
        shift = (player == ((uint8_t)~Duel_Seats & 1)) << 4;
        if ((mask & (0xf0u << shift)) == 0) return 0;
        if ((*(uint32_t *)spot & 0xfff) == 0) return 0;
        if ((mask & (PICK_MONSTER << shift)) && (spot[6] & 2)) face_ok = 1;
        if ((mask & (PICK_SET_MONSTER << shift)) && !(spot[6] & 2)) face_ok = 1;
        if ((mask & (PICK_IN_DEFENSE << shift)) && (spot[6] & 1)) defense_ok = 1;
        if ((((mask & (PICK_IN_ATTACK << shift)) && !(spot[6] & 1)) || defense_ok) && face_ok) return 1;
        return 0;
    }
    case PLACE_SPELL: {
        uint32_t asked;
        shift = (player == ((uint8_t)~Duel_Seats & 1)) << 4;
        asked = ((PICK_SET_SPELL | PICK_SPELL | PICK_TRAP) << shift) & mask;
        if (asked == 0) return 0;
        if ((*(uint32_t *)spot & 0xfff) == 0) return 0;
        if ((spot[6] & 2) == 0) {
            return ((PICK_SET_SPELL << shift) & mask) != 0;
        }
        if (asked != ((PICK_SET_SPELL << shift) & 0xffffu)) {
            uint32_t kind = type & 0xffff;
            uint32_t pick;
            if (kind == TYPE_TRAP) {
                pick = PICK_TRAP;
            } else {
                pick = PICK_SPELL;
            }
            return ((pick << shift) & mask) != 0;
        }
        return 0;
    }
    case PLACE_FIELD: {
        uint32_t field_card = ADDR(FieldPlace_Card) + side * 0xd44;
        uint16_t face_up;
        int matches = 0;
        uint8_t seats = Duel_Seats;
        if ((*(uint32_t *)field_card & 0xfff) == 0) return 0;
        face_up = (uint16_t)(*(uint16_t *)(ADDR(FieldPlace_Flags) + side * 0xd44) & 2);
        if (face_up) {
            shift = (player == ((uint8_t)~seats & 1)) << 4;
            if (mask & (PICK_SPELL << shift)) matches = 1;
        }
        if (!face_up) {
            shift = (player == ((uint8_t)~seats & 1)) << 4;
            if (mask & (PICK_SET_SPELL << shift)) return 1;
        }
        if (matches) return 1;
        return 0;
    }
    case PLACE_HAND:
        shift = (player == ((uint8_t)~Duel_Seats & 1)) << 4;
        if ((mask & (PICK_HAND << shift)) == 0) return 0;
        hand_count = *(uint8_t *)(ADDR(Player_HandCount) + side * 0xd44);
        if (index < (int32_t)hand_count) return 1;
        return 0;
    }
    return 0;
}
