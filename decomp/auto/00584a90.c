#include "../cards.h"

/* a field spell's effect: it claims the field square, driving out the other player's field card */
GAME_FN(0x584a90, CDECLCALL, uint16_t, Run_FieldCard, (Effect *effect)) {
#define FACE_UP(p) ((p)[6] & 2)
    uint32_t owner = OWNER(effect), other_id = ID(PLACE(1 - owner, 10));
    if (ID(PLACE(owner, EFFECT_AT(effect) >> 1 & 0x1f)) != EFFECT_ID(effect)) return 0;
    if (other_id && FACE_UP(PLACE(1 - owner, 10))) CALL(Place_DestroyBy, effect, 1 - owner, 10);

    for (uint32_t player = 0; player < 2; player++)
        for (uint32_t place = 0; place < 5; place++) {
            uint8_t *spot = PLACE(player, place);
            if (!ID(spot) || !FACE_UP(spot)) continue;
            uint32_t at = EFFECT_AT(effect);
            CALL(Event_AddLink, at & 1, (at >> 1 & 0x1f) << 8 | (at & 1), place << 8 | player, 8);
        }

    if (EFFECT_ID(effect) == other_id) return 0;
    uint32_t terrain = CALL(Terrain_FromKind, KIND(EFFECT_ID(effect)));
    CALL(Event_Post, (uint16_t)(EFFECT_AT(effect) << 15) | 0x11, terrain, 1, 0);
    if (KIND(other_id) != KIND_UMI) return 0;

    /* while Umi is out, Tornado Wall destroys every face-up spell and trap on the table */
    uint32_t places = 0;
    for (uint32_t player = 0; player < 2; player++)
        for (uint32_t place = PLACE_SPELL; place <= PLACE_FIELD; place++) {
            uint8_t *spot = PLACE(player, place);
            if (KIND(ID(spot)) == KIND_TORNADO_WALL && FACE_UP(spot) && !(spot[0x8c] & 0x20))
                places |= 1u << (player * 16 + place);
        }
    CALL(Field_DestroyBy, effect, places);
    return 0;
}
