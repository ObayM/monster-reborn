#include "../types/events.h"

/* puts it on the field and pays Chain Energy */
GAME_FN(0x5796c0, CDECLCALL, uint32_t, Hand_ActivateSpell, (uint32_t side, int32_t idx, uint32_t extra)) {
    uint32_t zone = CALL(Field_FindFreeSpellZone, side);
    uint32_t card = PLAYER_OF(side)->hand[idx].id;
    if ((uint16_t)CALL(Card_Type, card) == TYPE_SPELL && (uint16_t)CALL(Card_SpellIcon, card) == 2) {
        if (PLACE_OF(side, PLACE_FIELD)->card.id) {
            CALL(Place_Destroy, side, PLACE_FIELD, 0, card);
        }
        zone = PLACE_FIELD;
    }
    CALL(Player_PayChainEnergy, side);
    uint32_t ex = extra & 0xff;
    uint32_t packed = ((zone & 0xff) << 8) | (idx & 0xff);
    uint32_t kind = CALL(Card_Kind, card, packed, ex);
    CALL(Event_Post, EVENT_OF(side, EVENT_HAND_TO_SPELL), kind, packed, ex);
    return zone;
}
