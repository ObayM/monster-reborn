#include "../types/duel.h"

/* its race if the card put down as number without_stamp weren't there */
GAME_FN(0x56f6f0, CDECLCALL, uint32_t, Monster_RaceWithout, (uint32_t player, int32_t place, uint32_t without_stamp)) {
    uint32_t best_stamp = 0;
    Place *monster = PLACE_OF(player, place);
    uint32_t id = monster->card.id;
    uint32_t ignores_spells = CALL(Monster_IgnoresSpells, player, place);
    if ((uint16_t)id == 0)
        return 0;
    uint32_t race = CALL(Card_Type, id);
    /* only a face-up monster in a monster zone is touched by the cards looked for below */
    if (place >= 5 || !monster->face_up)
        return race;
    int32_t side = 0;
    do {
        int32_t zone = 0;
        do {
            Place *other = &PLAYERS[side & 1].places[zone];
            if (other->card.id != 0 && (uint16_t)CALL(Card_Kind, other->card.id) == KIND_PARASITE_PARACIDE
                && other->face_up) {
                int32_t mark = CALL(Place_FindMark, side, zone, KIND_PARASITE_PARACIDE);
                /* the mark's value is the player the Parasite works for */
                if (mark >= 0 && other->links[mark].value == player) {
                    uint16_t stamp = other->stamp;
                    if (stamp > (uint16_t)best_stamp && stamp != without_stamp) {
                        best_stamp = stamp;
                        race = 0xa;     /* Insect */
                    }
                }
            }
            Place *spell = &PLAYERS[side & 1].places[PLACE_SPELL + zone];
            if (spell->card.id != 0 && (uint16_t)CALL(Card_Kind, spell->card.id) == KIND_DNA_SURGERY
                && spell->face_up && !spell->negated && !spell->in_use) {
                uint16_t stamp = spell->stamp;
                if (stamp > (uint16_t)best_stamp && stamp != without_stamp) {
                    uint16_t declared = spell->value;
                    if (declared != 0) {
                        best_stamp = stamp;
                        race = declared;
                    }
                }
            }
        } while (++zone < 5);
    } while (++side < 2);

    for (int32_t i = 0; i < monster->link_count; i++) {
        uint16_t from = monster->link_from[i];
        uint32_t from_player = from & 0xff;
        uint32_t from_place = from >> 8;
        if (monster->links[i].type != LINK_EQUIP)
            continue;
        Place *equip = PLACE_OF(from_player, from_place);
        if (equip->card.id == 0 || equip->negated)
            continue;
        if (Duel_Flags & (1 << DUEL_FLAG_NO_EQUIPS_TODAY) || Duel_Flags & (1 << DUEL_FLAG_NO_EQUIPS))
            continue;
        if (ignores_spells != 0 && (uint16_t)CALL(Card_Type, FIELD(uint16_t, equip, 0) & 0xfff) != TYPE_TRAP)
            continue;
        if ((uint16_t)CALL(Card_Kind, FIELD(uint16_t, equip, 0) & 0xfff) == KIND_DRAGONIC_ATTACK) {
            uint16_t stamp = equip->stamp;
            if (stamp > (uint16_t)best_stamp && stamp != without_stamp)
                race = 1;       /* Dragon */
        }
    }
    return race & 0xffff;
}
