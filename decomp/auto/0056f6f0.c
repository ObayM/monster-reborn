#include "../types/duel.h"

/* the race of the monster in this place, as if the card put down as number without_stamp weren't there */
GAME_FN(0x56f6f0, CDECLCALL, uint32_t, Monster_RaceWithout, (uint32_t player, int32_t place, uint32_t without_stamp)) {
    uint8_t *table = (uint8_t *)ADDR(Place_Card);
    uint32_t side = player & 1;
    uint32_t best_stamp = 0;
    int32_t off = place * 0x90 + (int32_t)side * 0xd44;
    uint32_t id = FIELD(uint16_t, table, off) & 0xfff;
    int32_t ignores_spells = (int32_t)CALL(Monster_IgnoresSpells, player, place);
    uint32_t race;
    if ((uint16_t)id == 0) {
        return 0;
    }
    race = CALL(Card_Type, id);
    /* only a face-up monster in a monster zone is touched by the cards looked for below */
    if (place < 5 && (FIELD(uint8_t, table, off + 6) & 2) != 0) {
        int32_t scanned_side = 0;
        do {
            int32_t zone = 0;
            int32_t zone_off = 0;
            uint32_t spot_side = (uint32_t)scanned_side & 1;
            uint8_t *spot = table + 4 + spot_side * 0xd44;
            do {
                uint32_t card_word = FIELD(uint32_t, spot, -4);
                if ((card_word & 0xfff) != 0 &&
                        (uint16_t)CALL(Card_Kind, card_word & 0xfff) == KIND_PARASITE_PARACIDE &&
                        (FIELD(uint8_t, spot, 2) & 2) != 0) {   /* face up */
                    int32_t mark = (int32_t)CALL(Place_FindMark, scanned_side, zone, KIND_PARASITE_PARACIDE);
                    if (mark >= 0 &&
                            /* links[mark].value: the player the Parasite's mark names */
                            (uint32_t)FIELD(uint8_t, (uint8_t *)ADDR(Place_LinkValue),
                                            (zone_off + (int32_t)spot_side * 0x6a2 + mark) * 2) == player) {
                        uint16_t stamp = FIELD(uint16_t, spot, 0);
                        if (stamp > (uint16_t)best_stamp && (uint32_t)stamp != without_stamp) {
                            best_stamp = stamp;
                            race = 0xa; /* Insect */
                        }
                    }
                }
                card_word = FIELD(uint32_t, spot, 0x2cc);
                if ((card_word & 0xfff) != 0 &&
                        (uint16_t)CALL(Card_Kind, card_word & 0xfff) == KIND_DNA_SURGERY) {
                    uint32_t spell_flags = FIELD(uint16_t, spot, 0x2d2);
                    if (spell_flags & 2) {   /* face up, not negated, not on the chain */
                        uint32_t spell_state = FIELD(uint32_t, spot, 0x358);
                        if (((spell_flags >> 1) & ~(spell_state >> 5) & ~(spell_state >> 1) & 1) != 0) {
                            uint16_t stamp = FIELD(uint16_t, spot, 0x2d0);
                            if (stamp > (uint16_t)best_stamp && (uint32_t)stamp != without_stamp) {
                                uint16_t declared = FIELD(uint16_t, spot, 0x2d4);
                                if (declared != 0) {
                                    best_stamp = stamp;
                                    race = declared;
                                }
                            }
                        }
                    }
                }
                zone_off += 0x48;
                zone++;
                spot += 0x90;
            } while (zone_off < 0x168);
            scanned_side++;
        } while (scanned_side < 2);

        {
            uint32_t link_index = 0;
            if (FIELD(uint16_t, (uint8_t *)ADDR(Place_LinkCount), off) != 0) {
                uint8_t *link = (uint8_t *)ADDR(Place_LinkKind) + off;
                do {
                    uint16_t from = FIELD(uint16_t, link, -0x40);
                    uint32_t from_player = from & 0xff;
                    uint32_t from_place = (from >> 8) & 0xff;
                    if ((FIELD(uint8_t, link, 0) & 0xf) == LINK_EQUIP) {
                        uint32_t equip_side = from_player & 1;
                        uint8_t *equip = table + equip_side * 0xd44 + from_place * 0x90;
                        if ((FIELD(uint32_t, equip, 0) & 0xfff) != 0 &&
                                (FIELD(uint8_t, equip, 0x8c) & (1 << PLACE_FLAG_NEGATED)) == 0) {
                            uint32_t flags = Duel_Flags;
                            if ((flags & (1 << DUEL_FLAG_NO_EQUIPS_TODAY)) == 0 &&
                                    (flags & (1 << DUEL_FLAG_NO_EQUIPS)) == 0) {
                                if (ignores_spells == 0 ||
                                        (uint16_t)CALL(Card_Type, FIELD(uint16_t, equip, 0) & 0xfff) == TYPE_TRAP) {
                                    if ((uint16_t)CALL(Card_Kind, FIELD(uint16_t, equip, 0) & 0xfff) ==
                                            KIND_DRAGONIC_ATTACK) {
                                        uint16_t stamp = FIELD(uint16_t, equip, 4);
                                        if (stamp > (uint16_t)best_stamp && (uint32_t)stamp != without_stamp) {
                                            race = 1; /* Dragon */
                                        }
                                    }
                                }
                            }
                        }
                    }
                    link_index++;
                    link += 2;
                } while ((int32_t)link_index < (int32_t)FIELD(uint16_t, (uint8_t *)ADDR(Place_LinkCount), off));
            }
        }
        return race & 0xffff;
    }
    return race;
}
