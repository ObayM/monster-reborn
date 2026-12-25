#include "../types/duel.h"

/* lays a spell or trap card down in one of the zones */
GAME_FN(0x5686e0, CDECLCALL, void, Place_PutSpell, (uint32_t player, int32_t idx, Card *src, int32_t flag)) {
    Place *place = (Place *)((uint8_t *)ADDR(Place_Card) + (uint32_t)idx * 0x90 + (player & 1) * 0xd44);
    uint32_t kind = (uint16_t)(FIELD(uint16_t, src, 0) & 0xfff);

    CALL(MemZero, place, 0x90);
    CALL(Card_Copy, place, src);
    place->stamp = Place_NextStamp;
    Place_NextStamp = (uint16_t)(Place_NextStamp + 1);
    uint16_t flags = place->flags;
    place->value = 0;
    /* keeps the other flags (may_use among them), sets face_up */
    place->flags = (uint16_t)((flags & 0xfbc0) | (flag & 1) << 1);
    CALL(Place_SetFlag, player, idx, PLACE_FLAG_STOLEN, (uint32_t)(player != src->owner));
    if (flag == 0 && (uint16_t)CALL(Card_Type, kind) == TYPE_SPELL
        && (uint16_t)CALL(Card_SpellIcon, kind) != 5    /* not quick-play */
        && CALL(Field_CountActiveBoth, KIND_ANTI_SPELL_FRAGRANCE) == 0) {
        place->may_use = 1;
    }
}
