#include "../cards.h"

/* a field spell's effect: it claims the field square, driving out the other player's field card */
GAME_FN(0x584a90, CDECLCALL, uint16_t, Run_FieldCard, (Effect *effect)) {
    uint32_t owner = effect->player;
    uint32_t other_id = PLACE_OF(1 - owner, PLACE_FIELD)->card.id;
    if (PLACE_OF(owner, effect->place)->card.id != effect->id) return 0;
    if (other_id && PLACE_OF(1 - owner, PLACE_FIELD)->face_up)
        CALL(Place_DestroyBy, effect, 1 - owner, PLACE_FIELD);

    for (uint32_t player = 0; player < 2; player++)
        for (uint32_t place = 0; place < PLACE_SPELL; place++) {
            Place *spot = PLACE_OF(player, place);
            if (!spot->card.id || !spot->face_up) continue;
            uint32_t from_spot = TABLE_SPOT(effect->player, effect->place);
            CALL(Event_AddLink, effect->player, from_spot, TABLE_SPOT(player, place), LINK_FIELD);
        }

    if (effect->id == other_id) return 0;
    uint32_t terrain = CALL(Terrain_FromKind, KIND(effect->id));
    CALL(Event_Post, EVENT_OF(effect->player, EVENT_SET_TERRAIN), terrain, 1, 0);
    if (KIND(other_id) != KIND_UMI) return 0;

    /* while Umi is out, Tornado Wall destroys every face-up spell and trap on the table */
    uint32_t places = 0;
    for (uint32_t player = 0; player < 2; player++)
        for (uint32_t place = PLACE_SPELL; place <= PLACE_FIELD; place++) {
            Place *spot = PLACE_OF(player, place);
            if (KIND(spot->card.id) == KIND_TORNADO_WALL && spot->face_up && !spot->negated)
                places |= 1u << (player * 16 + place);
        }
    CALL(Field_DestroyBy, effect, places);
    return 0;
}
