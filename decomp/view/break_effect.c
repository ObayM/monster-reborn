/* Card break and explosion effects */
#include "../types/asset_list.h"
#include "../types/duel.h"
#include "../pictures.h"
#include "../types/screen_effect.h"
#include "../types/screen_object.h"

/* the break effect over a card: a screen object with the card's art and a picture set loaded from a layout file */
typedef struct BreakEffect {
    ScreenObject object;        /* 0x00 */
    uint32_t unknown_10;        /* 0x10 */
    int32_t x;                  /* 0x14 */
    int32_t y;                  /* 0x18 */
    CardSpot spot;              /* 0x1c */
    Layout layout;              /* 0x20 */
    CardArt art;                /* 0xac */
} BreakEffect;
_Static_assert(offsetof(BreakEffect, layout) == 0x20, "BreakEffect.layout");
_Static_assert(offsetof(BreakEffect, art) == 0xac, "BreakEffect.art");

/* builds the break effect over a card, loads its picture set and plays the sound */
GAME_FN(0x450c30, THISCALL, uint32_t, BreakEffect_Construct, (BreakEffect *self, uint32_t card, const CardSpot *spot_ptr))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    Layout *layout;
    CardArt *art;
    uint32_t layer, spot_word, path, prefix, text, card_art, vtbl, fn;
    uint64_t pos;
    uint32_t joined[4];

    CALL(ScreenObject_Construct, self, 1);
    layout = &self->layout;
    self->unknown_10 = 0;
    CALL(AssetList_Construct, layout);
    layout->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    /* the original stamps the low byte of the spot pointer into the allocator byte before tidying */
    layout->name.alloc = (uint8_t)(uintptr_t)spot_ptr;
    CALL(String_Tidy, &layout->name, 0);
    layout->list.vtbl = ADDR(Layout_Vtable);

    art = &self->art;
    CALL(CardArt_ConstructBase, art);
    art->card = -1;
    art->field_turned[0].obj = NULL;
    art->field_turned[0].vtbl = ADDR(CardPictureRef_Vtable);
    art->field_turned[0].prev = NULL;
    art->field_turned[0].next = NULL;
    CALL(SharedRef_InitCardPicture, &art->field_turned[1], 0, 0);
    CALL(SharedRef_InitCardPicture, &art->field_turned[2], 0, 0);
    CALL(SharedRef_InitCardPicture, &art->hand, 0, 0);
    CALL(SharedRef_InitCardPicture, &art->hand_turned, 0, 0);

    self->object.vtbl = ADDR(BreakEffect_Vtable);

    /* place 0xb layers its cards by index, every other place shares one layer */
    spot_word = spot_ptr->word;
    if ((spot_word & 0x3e) == 0x16)
        layer = ((spot_word >> 6) & 0xff) * 0x10 + 0x201;
    else
        layer = 0x110;
    self->object.layer = layer;

    spot_word = spot_ptr->word;
    pos = CALL64(Place_GetScreenPos, spot_word & 1, (spot_word >> 1) & 0x1f, (spot_word >> 6) & 0xff);
    self->x = (uint32_t)pos;
    self->y = (uint32_t)(pos >> 32);

    spot_word = spot_ptr->word;
    self->spot.word = (uint16_t)spot_word;

    /* the file name and the directory are built in String locals of the original stack frame */
    path = CALL(String_Construct, frame + 0x30, STR(0x5ebd30, "duel/effect/break.txt"), frame + 0x54);
    *(uint32_t *)(frame + 0x14) = path;
    prefix = CALL(String_Construct, frame + 0x20, STR(0x5eb5e0, "Mege/y/"), frame + 0x13);

    CALL(String_Concat, joined, prefix, path);
    vtbl = layout->list.vtbl;
    fn = *(uint32_t *)vtbl;
    CALL_THIS(fn, layout, joined[0], joined[1], joined[2], joined[3]);

    CALL(String_Tidy, frame + 0x20, 1);

    /* lets go of the file name's text */
    text = *(uint32_t *)(frame + 0x34);
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
    }

    spot_word = spot_ptr->word;
    card_art = (spot_word & 0x8000) ? card : 0;
    CALL(CardArt_SetCard, art, card_art);
    CALL(Sound_Play, 0x10000008, 0);
    return (uint32_t)self;
}

/* the break effect: the card picture that flies apart where a card is destroyed */
typedef struct IsBusy_BreakEffect {
    ScreenObject object;        /* 0x00 */
    int32_t count;              /* 0x10 */
    int32_t x;                  /* 0x14  where the effect is drawn */
    int32_t y;                  /* 0x18 */
    CardSpot spot;              /* 0x1c  the card that is breaking */
    Layout layout;              /* 0x20  the picture set of the effect */
    CardArt art;                /* 0xac  the card's own pictures */
} IsBusy_BreakEffect;
_Static_assert(offsetof(IsBusy_BreakEffect, layout) == 0x20, "BreakEffect.layout");
_Static_assert(offsetof(IsBusy_BreakEffect, art) == 0xac, "BreakEffect.art");

/* still busy while the count is under 64 */
GAME_FN(0x450e50, THISCALL, uint32_t, BreakEffect_IsBusy, (IsBusy_BreakEffect *effect))
{
    return effect->count < 64;
}

GAME_DELETE(0x450e60, BreakEffect_Delete, BreakEffect_Destruct)

static void Name_Free(String *name)
{
    char *text = name->text;
    if (text) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = (uint8_t)(users - 1);
    }
    String_Reset(name);
}

/* deletes the pictures and gives back the vector's memory */
static void Images_Destroy(Vector *images)
{
    OwnedPtr *first = (OwnedPtr *)images->first;
    OwnedPtr *last = (OwnedPtr *)images->last;
    for (OwnedPtr *picture = first; picture != last; picture++)
        CALL(OwnedPtr_Delete, picture, 0);
    images->last = (uint8_t *)first;
    /* the deletes may have changed the vector, so it's read again */
    for (OwnedPtr *picture = (OwnedPtr *)images->first; picture != first; picture++)
        CALL(OwnedPtr_Delete, picture, 0);
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
}

static void Layout_Destruct(Layout *layout)
{
    Name_Free(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);
    Images_Destroy(&layout->list.images);
    CALL(AssetList_Destruct, layout);
}

/* lets go of the card art, then of the effect's pictures */
GAME_FN(0x450e80, THISCALL, uint32_t, BreakEffect_Destruct, (uint8_t *self)) {
    CALL(CardArt_Destruct, self + 0xac);
    Layout_Destruct((Layout *)(self + 0x20));
    return CALL(ScreenObject_Destruct, self);
}

/* advance a counter by 0x10 and record in a flag byte whether it is still below 0x100 (signed) */
typedef struct CounterState CounterState;

struct CounterState {
    uint8_t pad0[4];   /* 0x00 */
    uint8_t flag;      /* 0x04 */
    uint8_t pad1[11];  /* 0x05..0x0f */
    int32_t value;     /* 0x10 */
};
_Static_assert(offsetof(CounterState, flag) == 0x04 && offsetof(CounterState, value) == 0x10, "CounterState");

GAME_FN(0x450fb0, THISCALL, uint32_t, Effect_AdvanceBy16, (CounterState *self)) {
    self->value += 0x10;
    self->flag = self->value < 0x100;
    return ((uint32_t)self->value & 0xffffff00u) | self->flag;
}

/* arithmetic shift right, written out on the unsigned value */
static int32_t Sar32(int32_t value, unsigned shift) {
    uint32_t result = (uint32_t)value >> shift;
    if (value < 0)
        result |= ~0u << (32 - shift);
    return result;
}

/* draws the five pieces flying off the card, then the card rippling apart */
GAME_FN(0x450fd0, THISCALL, uint32_t, BreakEffect_Draw, (ScreenEffect *self, uint32_t target)) {
    struct {
        uint8_t unused[0x10];
        int32_t value;          /* 0x10  first the picture's slot, then how far the pieces are */
        int32_t height;         /* 0x14 */
        int32_t width;          /* 0x18 */
        uint32_t piece;         /* 0x1c */
        uint32_t target_vtbl;   /* 0x20 */
    } *scratch = (void *)guest_frame();

    scratch->value = 0;
    void *picker = FIELD(void *, self, 0x70);
    VCALL(picker, 0, &scratch->value);
    int32_t index = scratch->value;
    ImageList *list = (ImageList *)((uint8_t *)self + 0x20);
    VCALL(list, 8, index, -1);
    index = scratch->value;
    FIELD(uint32_t *, self, 0x48)[index] = 0;
    uint32_t piece = FIELD(uint32_t *, self, 0x80)[index * 2 + 1];
    uint32_t get_size = FIELD(uint32_t, FIELD(uint32_t, piece, 0), SURFACE_GET_SIZE);
    scratch->piece = piece;
    CALL_THIS(get_size, piece, &scratch->width, &scratch->height);

    scratch->value = self->time / 8;
    for (int32_t i = 0; i < 0xa00; i += 0x200) {
        scratch->target_vtbl = FIELD(uint32_t, target, 0);
        int32_t turn = i / 5;
        uint32_t fade = (turn & ~0xff) | (uint8_t)(0xff - FIELD(uint8_t, self, 0x10));
        int32_t offset_y = Sar32(Math_Cosines[(turn - 0x80) & 0x1ff] * scratch->value, 16);
        int32_t offset_x = Sar32(Math_Cosines[turn & 0x1ff] * scratch->value, 16);
        int32_t half_height = scratch->height / 2;
        int32_t half_width = scratch->width / 2;
        int32_t y = FIELD(int32_t, self, 0x18) + offset_y - half_height;
        int32_t x = FIELD(int32_t, self, 0x14) + offset_x - half_width;
        uint32_t image = scratch->piece;
        uint32_t vtbl = scratch->target_vtbl;
        CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_ADD_MIX), target, image, x, y, fade, 0, 0, 0);
    }

    CardSpot *spot = (CardSpot *)((uint8_t *)self + 0x1c);
    uint32_t spot_word = spot->word;
    uint32_t seat = Duel_Seats;
    uint32_t flipped = (~seat & 1) ^ (~spot_word & 1);
    uint32_t turn = ((spot_word >> 14 & 1) + flipped * 2) * 90;
    CardArt *art = (CardArt *)((uint8_t *)self + 0xac);
    uint32_t card;
    if ((spot_word & 0x3e) == PLACE_HAND << 1)
        card = CALL(CardArt_GetHandPicture, art, turn);
    else
        card = CALL(CardArt_GetFieldPicture, art, turn);
    VCALL(card, SURFACE_GET_SIZE, &scratch->width, &scratch->height);

    int32_t level = 0x100 - Sar32(Math_Cosines[(self->time / 2 - 0x80) & 0x1ff], 8);
    int32_t y = FIELD(int32_t, self, 0x18) - scratch->height / 2;
    int32_t x = FIELD(int32_t, self, 0x14) - scratch->width / 2;
    return CALL(Wipe_RippleWide, target, card, x, y, level, 0, 0xff, 0);
}

/* Builds the explosion effect over the card at the spot and plays its sound. */
GAME_FN(0x4511d0, THISCALL, ScreenEffect *, ExplosionEffect_Construct,
        (ScreenEffect *self, uint32_t unused, CardSpot *spot))
{
    (void)unused;
    CALL(ScreenObject_Construct, self, 1);

    Layout *pictures = (Layout *)((uint8_t *)self + 0x20);
    self->time = 0;
    CALL(AssetList_Construct, pictures);
    pictures->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = (uint8_t)(uint32_t)spot;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);

    self->vtbl = ADDR(ExplosionEffect_Vtable);
    self->layer = 0x110;

    uint64_t position = CALL64(Place_GetScreenPos, spot->player, spot->place, spot->index);
    FIELD(uint32_t, self, 0x14) = (uint32_t)position;
    FIELD(uint32_t, self, 0x18) = (uint32_t)(position >> 32);
    FIELD(uint16_t, self, 0x1c) = spot->word;

    String name, folder;
    uint32_t path[4];
    uint32_t name_string = CALL(String_Construct, &name, STR(0x5ebd48, "duel/effect/explosion.txt"), &spot);
    uint32_t folder_string = CALL(String_Construct, &folder, STR(0x5eb5e0, "Mege/y/"), &ORIG_STACK(uint8_t, 0x13));
    CALL(String_Concat, path, folder_string, name_string);
    VCALL(pictures, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);

    char *text = folder.text;
    if (text) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = (uint8_t)(users - 1);
    }
    text = name.text;
    String_Reset(&folder);
    if (text) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = (uint8_t)(users - 1);
    }

    CALL(Sound_Play, 0x10000007, 0);
    return self;
}

GAME_DELETE(0x451370, ExplosionEffect_Delete, ExplosionEffect_Destruct)

/* Frees the explosion effect: its layout file name and picture vector, then the image list and the screen object base */
typedef struct ExplosionEffect ExplosionEffect;

struct ExplosionEffect {
    uint8_t pad00[0x20];        /* 0x00  the ScreenObject base */
    Layout layout;              /* 0x20 */
};
_Static_assert(offsetof(ExplosionEffect, layout) == 0x20, "ExplosionEffect.layout");

GAME_FN(0x451390, THISCALL, uint32_t, ExplosionEffect_Destruct, (ExplosionEffect *self)) {
    uint8_t *text = (uint8_t *)self->layout.name.text;
    if (text != 0) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = users - 1;
        }
    }
    String_Reset(&self->layout.name);
    self->layout.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->layout.list, 0x7fffffff);

    uint8_t *first = self->layout.list.images.first;
    uint8_t *last = self->layout.list.images.last;
    uint8_t *entry = first;
    for (; entry != last; entry += sizeof(OwnedPtr))
        CALL(OwnedPtr_Delete, entry, 0);
    self->layout.list.images.last = first;
    for (entry = self->layout.list.images.first; entry != first; entry += sizeof(OwnedPtr))
        CALL(OwnedPtr_Delete, entry, 0);
    CALL(Mem_Free, self->layout.list.images.first);
    self->layout.list.images.first = 0;
    self->layout.list.images.last = 0;
    self->layout.list.images.end = 0;

    CALL(AssetList_Destruct, &self->layout.list);
    return CALL(ScreenObject_Destruct, self);
}

/* the explosion, as far as drawing it goes; from 0x20 on it is the Layout of its pictures */
typedef struct Explosion {
    uint32_t vtbl;                   /* 0x00 */
    volatile uint8_t active;         /* 0x04 */
    uint8_t unknown_05[0x0b];
    volatile int32_t time;           /* 0x10 */
    volatile int32_t x;              /* 0x14 */
    volatile int32_t y;              /* 0x18 */
    uint32_t unknown_1c;
    uint32_t *volatile pictures;     /* 0x20  the Layout's vtable */
    uint8_t unknown_24[0x24];
    int32_t *volatile ages;          /* 0x48 */
    uint8_t unknown_4c[0x24];
    void *volatile picker;           /* 0x70 */
    uint8_t unknown_74[0x0c];
    OwnedPtr *volatile images;       /* 0x80 */
} Explosion;
_Static_assert(offsetof(Explosion, pictures) == 0x20 && offsetof(Explosion, images) == 0x80, "Explosion");

/* has the list load the picture for the number in the slot, leaving the number in id */
#define LOAD_PICTURE(number) \
    void *picker = self->picker; \
    VCALL(picker, 0, number); \
    uint32_t id = (uint32_t)*(number); \
    void *list = (void *)&self->pictures; \
    uint32_t *table = self->pictures; \
    CALL_THIS(table[2], list, id, 0xffffffff); \
    id = (uint32_t)*(number)

/* draws the flash, then the burst frame by frame, then the glow; the explosion ends at time 0xd0 */
GAME_FN(0x4514b0, THISCALL, void, ExplosionEffect_Draw, (Explosion *self, uint32_t dst)) {
    uint8_t *gf = (uint8_t *)guest_frame();
    int32_t *number = (int32_t *)(gf + 0x10);
    int32_t *height = (int32_t *)(gf + 0x14);
    int32_t *width = (int32_t *)(gf + 0x18);
    int32_t time = self->time;

    if (time >= 0x20 && time < 0x90) {
        int32_t fade = time + 0x60;
        uint32_t scale = (uint32_t)fade << 8;
        int32_t alpha = fade;
        if (alpha > 0xff) alpha = 0xff;

        *number = 1;
        LOAD_PICTURE(number);
        self->ages[id] = 0;
        int32_t x = self->x;
        int32_t y = self->y;
        void *image = self->images[id].ptr;
        CALL(Sprite_DrawBlendedRotated, dst, image, x, y, 0, scale, scale, alpha);
    }

    time = self->time;
    if (time >= 0x80 && time < 0xd0) {
        int32_t t5 = time * 5 - 0x280;
        int32_t frame = ((t5 + ((t5 >> 31) & 0x3f)) >> 6) + 2;
        if (frame >= 7) return;

        *number = frame;
        LOAD_PICTURE(number);
        self->ages[id] = 0;
        void *image = self->images[id].ptr;
        VCALL(image, SURFACE_GET_SIZE, width, height);

        int32_t tall = *height;
        int32_t top = self->y - tall / 2;
        int32_t wide = *width;
        int32_t left = self->x - wide / 2;
        VCALL(dst, 0x28, image, left, top, 0, 0, 0);
    }

    time = self->time;
    *width = time;
    if (time >= 0xd0) {
        self->active = 0;
    }
    if (time >= 0x80) return;

    {
        uint32_t scale = ((uint32_t)time + 0x80u) << 8;
        int32_t alpha = EASE((uint32_t)time - 0x40u) >> 8;
        if (alpha > 0xff) alpha = 0xff;

        *number = 0;
        LOAD_PICTURE(number);
        int32_t angle = *width;
        self->ages[id] = 0;
        int32_t x = self->x;
        int32_t y = self->y;
        void *image = self->images[id].ptr;
        CALL(Sprite_DrawBlendedRotated, dst, image, x, y, angle, scale, scale, alpha);
    }
}
