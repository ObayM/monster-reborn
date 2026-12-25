#include "../types/affect_marks.h"

static void StorePair64At(uint8_t *gf, uint32_t off, uint64_t pos) {
    *(volatile uint32_t *)(gf + off) = (uint32_t)pos;
    *(volatile uint32_t *)(gf + off + 4) = (uint32_t)(pos >> 32);
}

/* Marks every card that affects the one the viewer is pointing at */
GAME_FN(0x40e260, THISCALL, void, AffectMarks_Build, (AffectMarks *self, Surface *surface)) {
    uint8_t *gf = (uint8_t *)guest_frame();
    uint32_t card_object = Cursor_CardObject;

    *(volatile uint32_t *)(gf + 0x18) = (uint32_t)self;
    if (card_object == 0) return;

    uint32_t spot_ptr = CALL(CardView_GetSpot, card_object, (uint16_t *)(gf + 0x8));
    uint16_t spot = *(uint16_t *)spot_ptr;
    self->mode = 0;
    *(volatile uint16_t *)(gf + 0x2c) = spot;

    uint32_t row = (spot >> 1) & 0x1f;      /* which row of the table the card stands in */
    uint32_t place = ((spot >> 6) & 0xff) + row;
    uint32_t player = spot & 1;

    *(volatile uint32_t *)(gf + 0x8) = place;
    *(volatile uint32_t *)(gf + 0xc) = player;

    if ((int32_t)place > 10) return;

    uint32_t place_offset = place * 0x90 + player * 0xd44;
    *(volatile uint32_t *)(gf + 0x14) = place_offset;
    if ((*(uint32_t *)(ADDR(Place_Card) + place_offset) & 0xfff) == 0) return;

    if (row == 0) {
        for (uint32_t other_player = 0; other_player < 2; other_player++) {
            for (uint32_t other_place = 0; other_place < 5; other_place++) {
                if (CALL(Monster_IsBoostedBy, player, place, other_player, other_place) != 0) {
                    uint64_t pos = CALL64(Place_GetScreenPos, other_player, other_place, 0);
                    StorePair64At(gf, 0x30, pos);
                    CALL(AffectMarks_Draw, self, surface, (uint32_t *)(gf + 0x30), 5);
                }
            }
        }

        /* a Dragon Capture Jar somewhere can hold this face up dragon */
        if ((*(uint8_t *)(ADDR(Place_Flags) + place_offset) & 2) != 0) {
            if ((CALL(Monster_Race, player, place) & 0xffff) == 1) {
                for (uint32_t other_player = 0; other_player < 2; other_player++) {
                    for (uint32_t other_place = 5; other_place <= 10; other_place++) {
                        uint8_t *jar = (uint8_t *)(ADDR(SpellPlace_State) + (other_player & 1) * 0xd44 +
                                                   (other_place - 5) * 0x90);
                        uint32_t card_id = *(uint16_t *)(jar - 0x8c) & 0xfff;
                        if ((CALL(Card_Kind, card_id) & 0xffff) == 0x148) {
                            uint32_t flags_word = *(uint16_t *)(jar - 0x86);
                            if ((flags_word & 2) != 0) {
                                uint32_t state_word = *(uint32_t *)jar;
                                uint32_t shown = (flags_word >> 1) & ~(state_word >> 5) & ~(state_word >> 1) & 1;
                                if (shown != 0) {
                                    uint64_t pos = CALL64(Place_GetScreenPos, other_player, other_place, 0);
                                    StorePair64At(gf, 0x30, pos);
                                    CALL(AffectMarks_Draw, self, surface, (uint32_t *)(gf + 0x30), 2);
                                }
                            }
                        }
                    }
                }
            }
        }

        /* another Thousand Eyes Restrict somewhere on the table */
        {
            uint32_t card_id = *(uint16_t *)(ADDR(Place_Card) + place_offset) & 0xfff;
            uint32_t kind = CALL(Card_Kind, card_id);
            uint32_t itself_on_table = ((uint16_t)kind == 0x536) ? 1 : 0;
            uint32_t restrict_count = CALL(Field_CountActiveBoth, 0x536);
            uint32_t extra = restrict_count - itself_on_table;
            if ((int32_t)extra > 0) {
                uint64_t pos = CALL64(Place_GetScreenPos, player, place, 0);
                StorePair64At(gf, 0x30, pos);
                CALL(AffectMarks_Draw, self, surface, (uint32_t *)(gf + 0x30), 4);
            }
        }

        /* the field spell that changes this monster */
        {
            int32_t field_player = (int32_t)CALL(Monster_FindFieldSpell, player, place);
            if (field_player >= 0) {
                uint64_t pos = CALL64(Place_GetScreenPos, (uint32_t)field_player, 10, 0);
                StorePair64At(gf, 0x30, pos);
                CALL(AffectMarks_Draw, self, surface, (uint32_t *)(gf + 0x30), 3);
            }
        }
    } else if (row == 10) {
        for (uint32_t other_player = 0; other_player < 2; other_player++) {
            for (uint32_t other_place = 0; other_place < 5; other_place++) {
                uint8_t *monster = (uint8_t *)(ADDR(Place_Card) + (other_player & 1) * 0xd44 +
                                               other_place * 0x90);
                if ((*(uint32_t *)monster & 0xfff) != 0 &&
                    (*(uint8_t *)(monster + 6) & 2) != 0) {
                    int32_t field_player = (int32_t)CALL(Monster_FindFieldSpell, other_player, other_place);
                    if (field_player >= 0) {
                        uint64_t pos = CALL64(Place_GetScreenPos, other_player, other_place, 0);
                        StorePair64At(gf, 0x30, pos);
                        CALL(AffectMarks_Draw, self, surface, (uint32_t *)(gf + 0x30), 3);
                    }
                }
            }
        }
    }

    /* the marks lying directly on the selected card */
    for (uint32_t mark = 0; mark < (uint32_t)(*(volatile uint16_t *)(ADDR(Place_LinkCount) + place_offset)); mark++) {
        uint8_t *link = (uint8_t *)(ADDR(Place_LinkKind) + place_offset + mark * 2);
        uint32_t kind_byte = *link;
        uint32_t type = kind_byte & 0xf;
        uint16_t from = *(uint16_t *)(link - 0x40);
        uint32_t from_player = from & 0xff;
        uint32_t from_place = (from >> 8) & 0xff;

        *(volatile uint32_t *)(gf + 0x24) = mark;

        if (!(type == 1 || type == 2 || type == 4 || type == 5 || type == 6)) continue;

        {
            uint8_t *source = (uint8_t *)(ADDR(Place_Card) + from_place * 0x90 + (from_player & 1) * 0xd44);
            if ((*(uint32_t *)source & 0xfff) == 0) continue;

            if (place < 5) {
                uint32_t mark_kind = 2;
                uint32_t kind = CALL(Card_Kind, *(uint16_t *)source & 0xfff);
                uint16_t kind16 = (uint16_t)kind;
                if (kind16 == 0x52) {
                    mark_kind = 5;
                } else if (kind16 == 0x2d9 || kind16 == 0x534) {
                    mark_kind = 4;
                }
                *(volatile uint32_t *)(gf + 0x28) = mark_kind;
            }

            if (type == 2 || type == 6) {
                uint32_t mark_kind = *(volatile uint32_t *)(gf + 0x28);
                if (from_place >= 5) mark_kind = 2;
                {
                    uint64_t pos = CALL64(Place_GetScreenPos, from_player, from_place, 0);
                    *(volatile uint32_t *)(gf + 0x1c) = (uint32_t)pos;
                    *(volatile uint32_t *)(gf + 0x20) = (uint32_t)(pos >> 32);
                    CALL(AffectMarks_Draw, self, surface, (uint32_t *)(gf + 0x1c), mark_kind);
                }
            } else {
                uint32_t mark_kind = *(volatile uint32_t *)(gf + 0x28);
                if (from_place >= 5) mark_kind = 1;
                {
                    uint64_t pos = CALL64(Place_GetScreenPos, from_player, from_place, 0);
                    StorePair64At(gf, 0x30, pos);
                    CALL(AffectMarks_Draw, self, surface, (uint32_t *)(gf + 0x30), mark_kind);
                }
            }
        }
    }

    /* the selected card's own effects on every other card on the table */
    for (uint32_t other_player = 0; other_player < 2; other_player++) {
        for (uint32_t other_place = 0; other_place <= 10; other_place++) {
            uint8_t *other_links = (uint8_t *)(ADDR(Place_LinkCount) + (other_player & 1) * 0xd44 +
                                               other_place * 0x90);

            if ((*(uint32_t *)(other_links - 0xa) & 0xfff) == 0) continue;

            for (uint32_t other_mark = 0; other_mark < (uint32_t)(*(volatile uint16_t *)other_links); other_mark++) {
                uint8_t *other_link = other_links + 0x42 + other_mark * 2;
                uint32_t kind_byte = *other_link;
                uint32_t type = kind_byte & 0xf;
                uint16_t other_from = *(uint16_t *)(other_link - 0x40);

                uint64_t pos = CALL64(Place_GetScreenPos, other_player, other_place, 0);
                StorePair64At(gf, 0x30, pos);

                if (place < 5) {
                    uint32_t mark_kind = 2;
                    uint32_t kind = CALL(Card_Kind, *(uint16_t *)(ADDR(Place_Card) + place_offset) & 0xfff);
                    uint16_t kind16 = (uint16_t)kind;
                    if (kind16 == 0x52) {
                        mark_kind = 5;
                    } else if (kind16 == 0x2d9 || kind16 == 0x534) {
                        mark_kind = 4;
                    }
                    *(volatile uint32_t *)(gf + 0x2c) = mark_kind;
                }

                if (type == 1 || type == 4 || type == 5) {
                    uint16_t wanted_spot = (uint16_t)(((place & 0xff) << 8) | (player & 0xff));
                    if (other_from == wanted_spot) {
                        uint32_t mark_kind;
                        if (place >= 5) mark_kind = 1;
                        else mark_kind = *(volatile uint32_t *)(gf + 0x2c);
                        CALL(AffectMarks_Draw, self, surface, (uint32_t *)(gf + 0x30), mark_kind);
                    }
                } else if (type == 2 || type == 6) {
                    uint16_t wanted_spot = (uint16_t)(((place & 0xff) << 8) | (player & 0xff));
                    if (other_from == wanted_spot) {
                        uint32_t mark_kind;
                        if (place >= 5) mark_kind = 2;
                        else mark_kind = *(volatile uint32_t *)(gf + 0x2c);
                        CALL(AffectMarks_Draw, self, surface, (uint32_t *)(gf + 0x30), mark_kind);
                    }
                }
            }

            if ((*(uint8_t *)(other_links - 4) & 2) != 0) {
                if ((CALL(Monster_Race, other_player, other_place) & 0xffff) == 1) {
                    uint32_t card_id = *(uint16_t *)(ADDR(Place_Card) + place_offset) & 0xfff;
                    uint32_t kind = CALL(Card_Kind, card_id);
                    if ((uint16_t)kind == 0x148 &&
                        (*(uint8_t *)(ADDR(Place_Flags) + place_offset) & 2) != 0 &&
                        (*(uint8_t *)(ADDR(Place_State) + place_offset) & 0x20) == 0) {
                        uint64_t pos = CALL64(Place_GetScreenPos, other_player, other_place, 0);
                        StorePair64At(gf, 0x38, pos);
                        CALL(AffectMarks_Draw, self, surface, (uint32_t *)(gf + 0x38), 2);
                    }
                }
            }

            if (CALL(Monster_IsBoostedBy, other_player, other_place, player, place) != 0) {
                uint64_t pos = CALL64(Place_GetScreenPos, other_player, other_place, 0);
                StorePair64At(gf, 0x40, pos);
                CALL(AffectMarks_Draw, self, surface, (uint32_t *)(gf + 0x40), 5);
            }
        }
    }
}
