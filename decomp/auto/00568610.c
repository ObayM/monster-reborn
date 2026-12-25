#include "../types/duel.h"

/* puts a monster into an empty monster zone of a player's side: clears the place, copies the card in,
 * stamps it as newly put down and marks it as stolen when it changed owners */
GAME_FN(0x568610, CDECLCALL, void, Place_PutMonster,
    (uint32_t side, int32_t zone, Card *card, uint32_t defense, uint32_t face_up))
{
    uint32_t side_off = (side & 1) * 0xd44;
    uint32_t place_off = (uint32_t)zone * 0x90 + side_off;
    Place *place = (Place *)(ADDR(Place_Card) + place_off);

    CALL(MemZero, place, sizeof(Place));
    CALL(Card_Copy, place, card);

    place->stamp = Place_NextStamp;
    Place_NextStamp = (uint16_t)(Place_NextStamp + 1);

    /* bit 0: defense, bit 1: face up, bit 9: its effect can be used */
    uint16_t old_flags = place->flags;
    uint32_t new_bits = ((face_up & 1) | 0x100) << 1;
    place->flags = (uint16_t)(((old_flags & 0xfffc) ^ (defense & 1)) | new_bits);

    GAME_VAR(uint32_t, ADDR(Place_State) + place_off) |= 1u << PLACE_FLAG_POSITION_LOCKED;

    uint32_t stolen = side != (card->word >> 12 & 1);
    CALL(Place_SetFlag, side, zone, PLACE_FLAG_STOLEN, stolen);

    GAME_VAR(uint16_t, ADDR(Player_Attacked) + side_off) &= (uint16_t)~(1u << ((uint32_t)zone & 31));
}
