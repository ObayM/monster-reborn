/* Marks showing which cards affect the pointed one */
#include "../types/affect_marks.h"
#include "../types/asset_list.h"
#include "../types/duel.h"
#include "../pictures.h"

GAME_EMPTY_INIT(0x40da90, AffectMarks_StaticInit)

/* Builds the object and loads the layout "Mege/y/duel/effect/affect.txt". */
GAME_FN(0x40dac0, THISCALL, uint32_t, AffectMarks_Construct, (AffectMarks *self)) {
    uint8_t path_alloc = ORIG_STACK(uint8_t, 0x12);
    uint8_t folder_alloc = ORIG_STACK(uint8_t, 0x13);
    uint32_t path[4], folder[4], full[4], query[3];

    CALL(ScreenObject_Construct, self, 1);
    Layout *layout = &self->layout;
    self->phase = 0;
    CALL(AssetList_Construct, layout);
    ORIG_STACK(uint32_t, -0x24) = (uint32_t)(uintptr_t)self;
    layout->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    layout->name.alloc = path_alloc;
    CALL(String_Tidy, &layout->name, 0);
    layout->list.vtbl = ADDR(Layout_Vtable);
    Surface *strip = &self->strip;
    CALL(Surface_Construct, strip);
    self->card_view = 0;
    self->vtbl = ADDR(AffectMarks_Vtable);
    self->unknown_0c = 0x101;

    uint32_t path_string = CALL(String_Construct, path, STR(0x5eb5e8, "duel/effect/affect.txt"), &path_alloc);
    uint32_t folder_string = CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), &folder_alloc);
    CALL(String_Concat, full, folder_string, path_string);
    VCALL(layout, ASSETLIST_LOAD_FROM_FILE, full[0], full[1], full[2], full[3]);
    CALL(String_Tidy, folder, 1);
    uint8_t *text = (uint8_t *)path[1];
    if (text != 0) {
        uint8_t *users = text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) CALL(Mem_Free, users);
        else *users = count - 1;
    }

    query[0] = 1;
    query[1] = ORIG_STACK(uint32_t, 0x18);
    query[2] = ORIG_STACK(uint32_t, 0x1c);
    void *holder = layout->list.ref.obj;
    VCALL(holder, 0, &query[0]);
    VCALL(layout, ASSETLIST_USE, query[0], 0xffffffff);
    FIELD(uint32_t *, layout, 0x28)[query[0]] = 0;
    OwnedPtr *pictures = (OwnedPtr *)layout->list.images.first;
    void *picture = pictures[query[0]].ptr;
    VCALL(picture, SURFACE_GET_SIZE, &query[2], &query[1]);
    VCALL(strip, SURFACE_CREATE_CLEARED, query[2], query[1], 1);
    return (uint32_t)self;
}

GAME_DELETE(0x40dec0, AffectMarks_Delete, AffectMarks_Destruct)

/* tears down the strip, the layout's name and picture list, then the base objects */
GAME_FN(0x40dee0, THISCALL, uint32_t, AffectMarks_Destruct, (AffectMarks *self)) {
    Layout *layout = &self->layout;
    Vector *images = &layout->list.images;

    CALL(Surface_Destruct, &self->strip);

    char *text = layout->name.text;
    if (text != NULL) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = uses - 1;
        }
    }
    String_Reset(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);

    uint8_t *first = images->first;
    uint8_t *last = images->last;
    for (uint8_t *picture = first; picture != last; picture += 8)
        CALL(OwnedPtr_Delete, picture, 0);
    images->last = first;

    /* the deletes may have changed the list, so read it again */
    for (uint8_t *picture = images->first; picture != first; picture += 8)
        CALL(OwnedPtr_Delete, picture, 0);

    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;

    CALL(AssetList_Destruct, layout);
    return CALL(ScreenObject_Destruct, self);
}

/* scrolls the strips, starting over whenever the pointer moves to another card */
GAME_FN(0x40e010, THISCALL, void, AffectMarks_Update, (AffectMarks *self)) {
    self->phase = (self->phase + 8) & 0xff;
    uint32_t card_view = Cursor_CardObject;
    if (card_view != 0 && self->card_view != card_view) {
        self->phase = 0;
    }
    self->card_view = card_view;
}

typedef struct StripRect {
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
} StripRect;

static void claim_picture(ImageList *list, void *reader, int32_t *slot)
{
    VCALL(reader, 0, slot);
    VCALL(list, 8, *slot, -1);
    FIELD(uint32_t *, list, 0x28)[*slot] = 0;
}

static void *picture_image(ImageList *list, int32_t slot)
{
    return ((OwnedPtr *)(uintptr_t)list->images.first)[slot].ptr;
}

/* scrolls the layout's tile picture through the strip, wrapping around its bottom edge, then mixes the strip into
 * another picture */
GAME_FN(0x40e040, THISCALL, uint32_t, AffectMarks_DrawStrips, (AffectMarks *self, int32_t target)) {
    int32_t strip_width, strip_height, tile_width, tile_height, slot;
    StripRect source, wrapped;
    ImageList *pictures = &self->layout.list;

    VCALL(&self->strip, SURFACE_GET_SIZE, &strip_width, &strip_height);
    void *reader = pictures->ref.obj;
    slot = 0;
    claim_picture(pictures, reader, &slot);
    VCALL(picture_image(pictures, slot), SURFACE_GET_SIZE, &tile_width, &tile_height);

    int32_t offset = (int32_t)self->phase / 8;
    int32_t divisor = tile_height;
    source.left = 0;
    int32_t top = offset % divisor;
    source.right = strip_width;
    source.top = top;
    int32_t bottom = (offset + strip_height) % divisor;
    source.bottom = bottom;

    if (bottom < top) {
        reader = pictures->ref.obj;
        wrapped.right = strip_width;
        wrapped.left = 0;
        wrapped.top = 0;
        wrapped.bottom = bottom;
        slot = 0;
        claim_picture(pictures, reader, &slot);
        int32_t first_rows = tile_height - source.top;
        CALL(Surface_BlitConvert, &self->strip, picture_image(pictures, slot), 0, first_rows, &wrapped, 0, 0);
        source.bottom = tile_height;
    }

    reader = pictures->ref.obj;
    slot = 0;
    claim_picture(pictures, reader, &slot);
    CALL(Surface_BlitConvert, &self->strip, picture_image(pictures, slot), 0, 0, &source, 0, 0);

    int32_t into = target;
    VCALL(pictures->ref.obj, 0, &into);
    int32_t index = into;
    VCALL(pictures, 8, index, -1);
    FIELD(uint32_t *, pictures, 0x28)[index] = 0;
    return VCALL(&self->strip, 0x94, picture_image(pictures, index), 0, 0xff, 0, 0xff, 0);
}

/* redraws the strips when the mode changed, then draws them over the surface, faded by the current phase */
GAME_FN(0x40e1f0, THISCALL, uint32_t, AffectMarks_Draw,
        (AffectMarks *self, Surface *surface, const uint32_t *pos, int32_t param))
{
    if (self->mode != (uint32_t)param) {
        self->mode = (uint32_t)param;
        CALL(AffectMarks_DrawStrips, self, param);
    }

    uint32_t idx = (self->phase - 0x80u) & 0x1ffu;
    int32_t shift = *(int32_t *)(ADDR(Math_Cosines) + idx * 4u);
    shift >>= 8;
    int32_t prod = (int32_t)((uint32_t)shift * 7u);
    if (prod < 0) {
        prod += 7;
    }
    prod >>= 3;

    return VCALL(surface, SURFACE_DRAW_ALIGNED, &self->strip, pos[0], pos[1], 0, (uint32_t)prod);
}

/* reads only the low byte of the flags */
static int FaceUp(const Place *place)
{
    return *(const uint8_t *)&place->flags & 2;
}

static void StorePair64At(uint8_t *gf, uint32_t off, uint64_t pos) {
    *(volatile uint32_t *)(gf + off) = (uint32_t)pos;
    *(volatile uint32_t *)(gf + off + 4) = (uint32_t)(pos >> 32);
}

/* the mark a monster gets from its own card, by which card that is */
static uint32_t MarkOfKind(uint16_t kind)
{
    if (kind == KIND_CASTLE_OF_DARK_ILLUSIONS)
        return 5;
    if (kind == KIND_DARK_EYES_ILLUSIONIST || kind == KIND_BLIZZARD_DRAGON)
        return 4;
    return 2;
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

    if ((int32_t)place > PLACE_FIELD) return;

    uint32_t place_offset = place * 0x90 + player * 0xd44;
    *(volatile uint32_t *)(gf + 0x14) = place_offset;
    Place *pointed = (Place *)(ADDR(Place_Card) + place_offset);
    if (pointed->card.id == 0) return;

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
        if (FaceUp(pointed)) {
            if ((CALL(Monster_Race, player, place) & 0xffff) == 1) {
                for (uint32_t other_player = 0; other_player < 2; other_player++) {
                    for (uint32_t other_place = PLACE_SPELL; other_place <= PLACE_FIELD; other_place++) {
                        Place *jar = PLACE_OF(other_player, other_place);
                        if ((CALL(Card_Kind, jar->card.id) & 0xffff) == KIND_DRAGON_CAPTURE_JAR) {
                            uint32_t flags_word = jar->flags;
                            if ((flags_word & 2) != 0) {
                                uint32_t state_word = jar->state;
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
            uint32_t kind = CALL(Card_Kind, pointed->card.id);
            uint32_t itself_on_table = ((uint16_t)kind == KIND_THOUSAND_EYES_RESTRICT) ? 1 : 0;
            uint32_t restrict_count = CALL(Field_CountActiveBoth, KIND_THOUSAND_EYES_RESTRICT);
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
    } else if (row == PLACE_FIELD) {
        for (uint32_t other_player = 0; other_player < 2; other_player++) {
            for (uint32_t other_place = 0; other_place < 5; other_place++) {
                Place *monster = PLACE_OF(other_player, other_place);
                if (monster->card.id != 0 && FaceUp(monster)) {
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
    for (uint32_t mark = 0; mark < (uint32_t)*(volatile uint16_t *)&pointed->link_count; mark++) {
        uint32_t type = pointed->links[mark].kind & 0xf;
        uint16_t from = pointed->link_from[mark];
        uint32_t from_player = from & 0xff;
        uint32_t from_place = (from >> 8) & 0xff;

        *(volatile uint32_t *)(gf + 0x24) = mark;

        if (!(type == 1 || type == 2 || type == 4 || type == 5 || type == 6)) continue;

        {
            Place *source = PLACE_OF(from_player, from_place);
            if (source->card.id == 0) continue;

            if (place < 5) {
                *(volatile uint32_t *)(gf + 0x28) = MarkOfKind(CALL(Card_Kind, source->card.id));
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
        for (uint32_t other_place = 0; other_place <= PLACE_FIELD; other_place++) {
            Place *other = PLACE_OF(other_player, other_place);

            if (other->card.id == 0) continue;

            for (uint32_t other_mark = 0; other_mark < (uint32_t)*(volatile uint16_t *)&other->link_count; other_mark++) {
                uint32_t type = other->links[other_mark].kind & 0xf;
                uint16_t other_from = other->link_from[other_mark];

                uint64_t pos = CALL64(Place_GetScreenPos, other_player, other_place, 0);
                StorePair64At(gf, 0x30, pos);

                if (place < 5) {
                    *(volatile uint32_t *)(gf + 0x2c) = MarkOfKind(CALL(Card_Kind, pointed->card.id));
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

            if (FaceUp(other)) {
                if ((CALL(Monster_Race, other_player, other_place) & 0xffff) == 1) {
                    uint32_t card_id = pointed->card.id;
                    uint32_t kind = CALL(Card_Kind, card_id);
                    if ((uint16_t)kind == KIND_DRAGON_CAPTURE_JAR &&
                        FaceUp(pointed) &&
                        (*(uint8_t *)&pointed->state & 0x20) == 0) {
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
