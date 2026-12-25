/* Setting a card face down */
#include "../types/asset_list.h"
#include "../pictures.h"
#include "../types/screen_effect.h"

/* constructor of the set card effect: loads its pictures and picks 8 random points around the card */
GAME_FN(0x44efd0, THISCALL, SetEffect *, SetEffect_Construct, (SetEffect *self, uint32_t kind, CardSpot *spot))
{
    uint8_t empty_alloc = 0;
    uint32_t path[4];
    Layout *pictures = &self->pictures;
    CardArt *art = &self->art;

    CALL(ScreenObject_Construct, self, 1);
    self->effect.time = 0;

    CALL(ImageList_ConstructBase, pictures);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    CALL(Vector_ConstructWithAlloc, &pictures->name, &empty_alloc);
    pictures->list.vtbl = ADDR(Layout_Vtable);

    CALL(CardArt_ConstructBase, art);
    art->card = -1;
    CALL(SharedRef_InitCardPicture, &art->field_turned[0], 0, 0);
    CALL(SharedRef_InitCardPicture, &art->field_turned[1], 0, 0);
    CALL(SharedRef_InitCardPicture, &art->field_turned[2], 0, 0);
    CALL(SharedRef_InitCardPicture, &art->hand, 0, 0);
    CALL(SharedRef_InitCardPicture, &art->hand_turned, 0, 0);

    self->effect.vtbl = ADDR(SetEffect_Vtable);
    self->effect.layer = 0x110;

    uint64_t position = CALL64(Place_GetScreenPos, spot->player, spot->place, spot->index);
    self->x = (uint32_t)position;
    self->y = (uint32_t)(position >> 32);
    self->spot = spot->word;
    self->is_monster = CALL(Card_IsMonster, kind) != 0;

    /* the address of spot itself goes into String_Construct as the allocator, which may write it */
    CardSpot *where = spot;
    String name, folder;
    uint32_t name_string = CALL(String_Construct, &name, STR(0x5ebccc, "duel/effect/set.txt"), &spot);
    uint32_t folder_string = CALL(String_Construct, &folder, STR(0x5eb5e0, "Mege/y/"), &empty_alloc);
    CALL(String_Concat, path, folder_string, name_string);
    VCALL(pictures, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, &folder, 1);
    CALL(String_Tidy, &name, 1);

    CALL(CardArt_SetCard, art, where->face_up ? kind : 0);

    int32_t angle = 0;
    int32_t *point = self->ring[0];
    do {
        int32_t radius = (CALL(Random_Next, ADDR(Rand_Twister)) & 0x1f) + 0x10;
        int32_t center_x = self->x;
        int32_t turn = angle / 8;
        angle += 0x200;
        int32_t cosine = Math_Cosines[turn & 0x1ff];
        int32_t sine = Math_Cosines[(turn - 0x80) & 0x1ff];
        point[0] = ((int32_t)((uint32_t)cosine * (uint32_t)radius) >> 16) + center_x;
        point[1] = ((int32_t)((uint32_t)sine * (uint32_t)radius) >> 16) + self->y;
        point += 2;
    } while (angle < 0x1000);
    return self;
}

GAME_DELETE(0x44f220, SetEffect_Delete, SetEffect_Destruct)

/* destructor: frees the card art and the layout's name string, empties the layout's picture list, then the base classes */
GAME_FN(0x44f240, THISCALL, uint32_t, SetEffect_Destruct, (SetEffect *self)) {
    Layout *pictures = &self->pictures;
    Vector *images = &pictures->list.images;
    char *text;
    uint8_t users;
    OwnedPtr *first;
    OwnedPtr *last;
    OwnedPtr *slot;

    CALL(CardArt_Destruct, &self->art);

    text = pictures->name.text;
    if (text != NULL) {
        users = FIELD(uint8_t, text - 1, 0);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            FIELD(uint8_t, text - 1, 0) = (uint8_t)(users - 1);
        }
    }
    pictures->name.text = NULL;
    pictures->name.length = 0;
    pictures->name.room = 0;
    pictures->list.vtbl = ADDR(ImageList_Vtable);

    /* slot 0x14 of ImageList_Vtable: drop every loaded picture (the list is asked for room it can never have) */
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    first = (OwnedPtr *)images->first;
    last = (OwnedPtr *)images->last;
    for (slot = first; slot != last; slot += 1) {
        CALL(OwnedPtr_Delete, slot, 0);
    }
    images->last = (uint8_t *)first;

    slot = (OwnedPtr *)images->first;
    while (slot != first) {
        CALL(OwnedPtr_Delete, slot, 0);
        slot += 1;
    }
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;

    CALL(AssetList_Destruct, &pictures->list);
    return CALL(ScreenObject_Destruct, self);
}

/* Adds 12 to the timer; the effect stays busy while it is at most 0x100. */
GAME_FN(0x44f370, THISCALL, uint32_t, SetEffect_Update, (SetEffect *setEffect)) {
    uint32_t time = setEffect->effect.time + 0x0c;
    uint8_t busy = (int32_t)time <= 0x100;

    setEffect->effect.time = time;
    setEffect->effect.busy = busy;

    return (time & 0xffffff00u) | busy;
}

/* arithmetic shift right, written out on the unsigned value */
static int32_t Sar32(uint32_t value, int shift) {
    uint32_t shifted = value >> shift;
    if (value & 0x80000000u)
        shifted |= ~0u << (32 - shift);
    return shifted;
}

/* draws the card being set and the ring of eight marks closing around it */
GAME_FN(0x44f390, THISCALL, void, SetEffect_Draw, (SetEffect *self, uint32_t target)) {
    int32_t height = 0;
    int32_t width = 0;
    int32_t piece;

    int32_t time = self->effect.time;
    int32_t angle = Sar32(-EASE(time / 2), 8);
    int32_t scale = time < 0x80 ? 0x10000 : time << 9;
    int32_t fade = Sar32(EASE(time - 0x80) * 0xb0, 16);

    CardSpot *spot = (CardSpot *)&self->spot;
    uint32_t seat = ~Duel_Seats & 1;
    uint32_t spot_word = spot->word;
    uint32_t turn = ((spot_word >> 14 & 1) + 2 * (seat ^ (~spot_word & 1))) * 90;
    uint32_t card_picture = CALL(CardArt_GetFieldPicture, &self->art, turn);
    VCALL(card_picture, SURFACE_GET_SIZE, &width, &height);

    int32_t shrink = Sar32(EASE(self->effect.time - 0x80), 9);
    int32_t x = self->x - width / 2;
    int32_t y = self->y - height / 2;
    VCALL(target, SURFACE_ADD_MIX, card_picture, x, y, shrink, 0, 0, 0);

    piece = !self->is_monster;
    uint32_t glow = picture(&self->pictures, &piece);
    CALL(Sprite_DrawBlendedRotated, target, glow, self->x, self->y, angle, scale, scale, fade);

    piece = 2;
    uint32_t mark_picture = picture(&self->pictures, &piece);
    VCALL(mark_picture, SURFACE_GET_SIZE, &width, &height);

    int32_t *point = self->ring[0];
    for (int32_t delay = 0; delay < 0x80; delay += 0x10, point += 2) {
        int32_t age = self->effect.time - delay;
        int32_t step = age / 8;
        if (age >= 0) {
            piece = (step & 1) + 2 * !self->is_monster + 2;
            uint32_t mark = picture(&self->pictures, &piece);
            uint32_t vtbl = FIELD(uint32_t, target, 0);
            int32_t mark_y = point[1] - step * step / 16 - height / 2;
            int32_t mark_x = point[0] - width / 2;
            CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_ADD_MIX_KEYED), target, mark, mark_x, mark_y, fade, 0, 0, 0);
        }
    }
}
