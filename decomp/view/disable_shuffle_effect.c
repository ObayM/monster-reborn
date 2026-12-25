/* Chain disable and deck shuffle effects */
#include "../types/asset_list.h"
#include "../types/duel.h"
#include "../types/image_list.h"
#include "../pictures.h"
#include "../types/screen_object.h"
#include "../types/surface.h"

/* the chain-disable display: a ScreenObject with a card word and a Layout of its own */
typedef struct DisableEffect {
    ScreenObject object;        /* 0x00 */
    uint32_t unknown_10;        /* 0x10 */
    uint16_t card_word;         /* 0x14 */
    Layout layout;              /* 0x18 */
} DisableEffect;
_Static_assert(offsetof(DisableEffect, layout) == 0x18, "DisableEffect.layout");

/* Builds the chain-disable display: a Layout whose pictures come from "Mege/y/duel/chain/disable.txt". */
GAME_FN(0x452f20, THISCALL, uint32_t, DisableEffect_Construct, (DisableEffect *self, const uint16_t *source)) {
    Layout *layout = &self->layout;
    uint32_t layout_alloc;
    String file_name;
    String folder_name;
    uint32_t full_name[4];      /* a String the concatenation fills */
    uint8_t *file_ref, *folder_ref;
    uint8_t stack_alloc;
    int32_t count, i;

    CALL(ScreenObject_Construct, &self->object, 1);

    self->unknown_10 = 0;
    self->card_word = *source;

    layout_alloc = (uint32_t)(uintptr_t)layout;
    CALL(AssetList_Construct, layout);

    layout->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &layout->list.images);

    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;

    layout->name.alloc = (uint8_t)layout_alloc;
    CALL(String_Tidy, &layout->name, 0);

    layout->list.vtbl = ADDR(Layout_Vtable);
    self->object.vtbl = ADDR(DisableEffect_Vtable);

    file_ref = (uint8_t *)CALL(String_Construct, &file_name, STR(0x5ebdb0, "duel/chain/disable.txt"), (uint8_t *)&layout_alloc);

    /* Keep this read at this point: it observes a byte in the original stack frame. */
    stack_alloc = ORIG_STACK(uint8_t, 0x13);
    folder_ref = (uint8_t *)CALL(String_Construct, &folder_name, STR(0x5eb5e0, "Mege/y/"), &stack_alloc);

    CALL(String_Concat, &full_name, folder_ref, file_ref);

    VCALL(layout, ASSETLIST_LOAD_FROM_FILE, full_name[0], full_name[1], full_name[2], full_name[3]);

    CALL(String_Tidy, &folder_name, 1);
    CALL(String_Tidy, &file_name, 1);

    count = (int32_t)VCALL(layout, 0x24);
    i = 0;
    while (i < count) {
        VCALL(layout, ASSETLIST_USE, i, 0xffffffffu);
        i++;
        count = (int32_t)VCALL(layout, 0x24);
    }

    self->object.layer = 0x111;
    return (uint32_t)(uintptr_t)self;
}

GAME_DELETE(0x453060, DisableEffect_Delete, DisableEffect_Destruct)

GAME_FN(0x453080, THISCALL, uint32_t, DisableEffect_Destruct, (uint8_t *self)) {
    Layout *layout = (Layout *)(self + 0x18);

    char *text = layout->name.text;
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = count - 1;
        }
    }
    String_Reset(&layout->name);

    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), layout, 0x7fffffff);

    /* the images vector's destructor, written out */
    Vector *images = &layout->list.images;
    uint8_t *last = images->last;
    uint8_t *first = images->first;
    for (uint8_t *image = first; image != last; image += sizeof(OwnedPtr)) {
        CALL(OwnedPtr_Delete, image, 0);
    }
    images->last = first;
    for (uint8_t *image = images->first; image != first; image += sizeof(OwnedPtr)) {
        CALL(OwnedPtr_Delete, image, 0);
    }
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;

    CALL(AssetList_Destruct, layout);
    return CALL(ScreenObject_Destruct, self);
}

/* Counts up and stays active for the first 24 frames. */
GAME_FN(0x4531a0, THISCALL, void, DisableEffect_Update, (uint8_t *self)) {
    int32_t count = FIELD(int32_t, self, 0x10) + 1;
    FIELD(int32_t, self, 0x10) = count;
    ((ScreenObject *)self)->active = (uint8_t)(count < 24);
}

/* Draws one of the six disabled-card slots, turned or straight, centred on its place */
typedef struct DisableCounter { uint32_t vtbl; } DisableCounter;

typedef struct DisableEntry { uint32_t pad; void *card; } DisableEntry;

typedef struct DisableSlot {
    uint8_t pad[0x10];
    int32_t slot_pos;                /* 0x10 */
    uint16_t place;                  /* 0x14  bit 0 player, bits 1-5 place, bits 6-13 card, bit 14 turned */
    uint8_t pad2[2];
    struct { uint32_t vtbl; } list;  /* 0x18 */
    uint8_t pad3[0x40 - 0x1c];
    uint32_t *drawn;                 /* 0x40 */
    uint8_t pad4[0x68 - 0x44];
    DisableCounter *counter;         /* 0x68 */
    uint8_t pad5[0x78 - 0x6c];
    DisableEntry *entries;           /* 0x78 */
} DisableSlot;

GAME_FN(0x4531c0, THISCALL, uint32_t, DisableEffect_Draw, (DisableSlot *self, void *ctx)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *index_out = (uint32_t *)(frame + 0x10);
    uint32_t *height_out = (uint32_t *)(frame + 0x14);
    uint32_t *width_out = (uint32_t *)(frame + 0x18);

    uint16_t flags = self->place;
    uint64_t screen = CALL64(Place_GetScreenPos,
                             (uint32_t)(flags & 1),
                             (uint32_t)((flags >> 1) & 0x1f),
                             (int32_t)((flags >> 6) & 0xff));
    uint32_t center_x = (uint32_t)screen;
    uint32_t center_y = (uint32_t)(screen >> 32);

    uint32_t slot = (uint32_t)((self->slot_pos / 2) % 6);

    DisableCounter *counter = self->counter;
    *index_out = slot;
    VCALL(counter, 0, index_out);

    uint32_t index = *index_out;
    VCALL(&self->list, 8, index, 0xffffffffu);

    uint32_t *drawn = self->drawn;
    index = *index_out;
    drawn[index] = 0;

    DisableEntry *entries = self->entries;
    index = *index_out;
    void *card = entries[index].card;
    VCALL(card, 0x38, width_out, height_out);

    if (self->place & 0x4000) {
        int32_t width = (int32_t)*width_out;
        int32_t height = (int32_t)*height_out;
        uint32_t x = center_x - (uint32_t)(height / 2);
        uint32_t y = center_y - (uint32_t)(width / 2);
        return CALL(Sprite_DrawTurned, ctx, card, x, y, 0x5a, 0x10000);
    }
    int32_t height = (int32_t)*height_out;
    int32_t width = (int32_t)*width_out;
    uint32_t x = center_x - (uint32_t)(width / 2);
    uint32_t y = center_y - (uint32_t)(height / 2);
    return VCALL(ctx, 0x4c, card, x, y, 0, 0, 0);
}

/* Constructs the shuffle effect and loads its layout file */
GAME_FN(0x4532c0, THISCALL, uint8_t *, ShuffleEffect_Construct, (uint8_t *self, uint32_t arg)) {
    CALL(ScreenObject_Construct, self, 1u);
    FIELD(uint32_t, self, 0x10) = arg;
    FIELD(uint32_t, self, 0x14) = 0;

    Layout *layout = (Layout *)(self + 0x18);
    uint32_t alloc_slot = (uint32_t)(uintptr_t)layout;

    CALL(AssetList_Construct, layout);
    layout->list.vtbl = ADDR(ImageList_BaseVtable);

    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);

    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;

    layout->name.alloc = (uint8_t)alloc_slot;
    CALL(String_Tidy, &layout->name, 0u);

    layout->list.vtbl = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0x00) = ADDR(ShuffleEffect_Vtable);

    String shuffle;
    String prefix;
    String full;
    uint32_t shuffle_ref = CALL(String_Construct, (uint8_t *)&shuffle,
                                STR(0x5ebdc8, "duel/effect/shuffle.txt"), (uint8_t *)&alloc_slot);
    uint8_t empty_alloc = ORIG_STACK(uint8_t, 0x13);
    uint32_t prefix_ref = CALL(String_Construct, (uint8_t *)&prefix, STR(0x5eb5e0, "Mege/y/"), &empty_alloc);
    CALL(String_Concat, (uint8_t *)&full, prefix_ref, shuffle_ref);

    uint32_t *full_words = (uint32_t *)&full;
    VCALL(layout, ASSETLIST_LOAD_FROM_FILE, full_words[0], full_words[1], full_words[2], full_words[3]);

    CALL(String_Tidy, &prefix, 1u);
    CALL(String_Tidy, &shuffle, 1u);

    int32_t count = (int32_t)VCALL(layout, 0x24);
    int32_t i = 0;
    while (i < count) {
        VCALL(layout, ASSETLIST_USE, (uint32_t)i, 0xffffffffu);
        i++;
        count = (int32_t)VCALL(layout, 0x24);
    }

    ((ScreenObject *)self)->layer = 0x700;
    return self;
}

GAME_DELETE(0x453400, ShuffleEffect_Delete, ShuffleEffect_Destruct)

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
    CALL(Mem_Free, first);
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

GAME_FN(0x453420, THISCALL, uint32_t, ShuffleEffect_Destruct, (uint8_t *self)) {
    Layout_Destruct((Layout *)(self + 0x18));
    return CALL(ScreenObject_Destruct, self);
}

/* advances a counter by 8 and records whether it is still below 0x144 */
GAME_FN(0x453540, THISCALL, uint32_t, ShuffleEffect_Update, (Effect *effect)) {
    int32_t count = FIELD(int32_t, effect, 0x14) + 8;
    FIELD(int32_t, effect, 0x14) = count;
    uint32_t running = count < 0x144;
    FIELD(uint8_t, effect, 0x4) = (uint8_t)running;
    return (uint32_t)count & 0xffffff00u | running;
}

/* the deck being shuffled */
typedef struct ShuffleEffect {
    uint32_t vtbl;              /* 0x00 */
    uint8_t unknown_04[0x0c];
    uint32_t place;             /* 0x10 */
    int32_t time;               /* 0x14 */
    Layout pictures;            /* 0x18  0 is the deck, 1..5 the cards flickering over it */
} ShuffleEffect;
_Static_assert(offsetof(ShuffleEffect, pictures) == 0x18, "ShuffleEffect");

typedef struct ShuffleScratch {
    uint8_t unknown_00[0x10];
    uint32_t number;            /* 0x10  the picture to load, and later the x of the place */
    uint32_t place_y;           /* 0x14 */
    uint32_t height;            /* 0x18 */
    uint32_t width;             /* 0x1c */
    uint32_t cards_width;       /* 0x20 */
    union {
        uint32_t picture;
        uint32_t factor;
    } cards;                    /* 0x24 */
    uint32_t growth;            /* 0x28 */
    uint32_t cards_height;      /* 0x2c */
    uint32_t size[2];           /* 0x30  the width and height drawn at */
} ShuffleScratch;

static int32_t ShuffleEffect_Half(int32_t value)
{
    return value / 2;
}

static int32_t ShuffleEffect_Div256(int32_t value)
{
    return value / 256;
}

/* has the list load the picture for the number, then marks it as just used */
static uint32_t ShuffleEffect_Load(ShuffleEffect *self, ShuffleScratch *scratch)
{
    void *picker = self->pictures.list.ref.obj;
    uint32_t index;

    VCALL(picker, 0, &scratch->number);
    index = scratch->number;
    VCALL(&self->pictures, 8, index, 0xffffffff);
    index = scratch->number;
    ((int32_t *)FIELD(uint32_t, &self->pictures, 0x28))[index] = 0;
    return index;
}

static uint32_t ShuffleEffect_Picture(ShuffleEffect *self, uint32_t index)
{
    return (uint32_t)((OwnedPtr *)self->pictures.list.images.first)[index].ptr;
}

static void ShuffleEffect_GetSize(uint32_t picture, uint32_t *width, uint32_t *height)
{
    VCALL(picture, SURFACE_GET_SIZE, width, height);
}

static uint32_t ShuffleEffect_DrawPicture(Surface *dst, uint32_t picture, uint32_t x, uint32_t y)
{
    return VCALL(dst, 0x4c, picture, x, y, 0, 0, 0);
}

static uint32_t ShuffleEffect_DrawScaled(Surface *dst, uint32_t picture, uint32_t x, uint32_t y,
                                         uint32_t scale, uint32_t *size)
{
    return VCALL(dst, SURFACE_DRAW_FADED, picture, x, y, scale, 0, size, 0);
}

/* draws the deck in the middle with cards flickering over it, or flying to or from its place */
GAME_FN(0x453560, THISCALL, uint32_t, ShuffleEffect_Draw, (ShuffleEffect *self, Surface *dst))
{
    ShuffleScratch *scratch = (ShuffleScratch *)guest_frame();
    uint32_t center_x = GAME_VAR(uint32_t, 0x5db570);
    uint32_t index;
    uint32_t picture;
    int32_t time;

    scratch->number = 0;
    scratch->size[0] = center_x;

    index = ShuffleEffect_Load(self, scratch);
    picture = ShuffleEffect_Picture(self, index);
    ShuffleEffect_GetSize(picture, &scratch->width, &scratch->height);

    time = self->time;
    scratch->number = (uint32_t)((time / 8) % 5 + 1);

    index = ShuffleEffect_Load(self, scratch);
    picture = ShuffleEffect_Picture(self, index);
    scratch->cards.picture = picture;
    ShuffleEffect_GetSize(picture, &scratch->cards_width, &scratch->cards_height);

    time = self->time;
    if (time >= 0x40 && time <= 0x100) {
        if ((time & 0x3f) == 0) {
            CALL(Sound_Play, 0x1000000f, 0);
        }

        scratch->number = 0;
        ShuffleEffect_Load(self, scratch);

        {
            int32_t width = (int32_t)scratch->width;
            int32_t height = (int32_t)scratch->height;
            uint32_t x = center_x - (uint32_t)ShuffleEffect_Half(width);
            uint32_t y = 300 - (uint32_t)ShuffleEffect_Half(height);

            ShuffleEffect_DrawPicture(dst, ShuffleEffect_Picture(self, scratch->number), x, y);
        }

        {
            int32_t cards_width = (int32_t)scratch->cards_width;
            int32_t height = (int32_t)scratch->height;
            uint32_t x = center_x - (uint32_t)ShuffleEffect_Half(cards_width);
            uint32_t y = 326 - (uint32_t)ShuffleEffect_Half(height);

            return ShuffleEffect_DrawPicture(dst, scratch->cards.picture, x, y);
        }
    } else {
        uint64_t place = CALL64(Place_GetScreenPos, self->place, 0xd, 0);
        int32_t now = self->time;
        uint32_t place_x = (uint32_t)place;
        uint32_t place_y = (uint32_t)(place >> 32);
        uint32_t away;
        uint32_t growth;
        int32_t half_growth;
        uint32_t factor;
        uint32_t product;
        int32_t offset_x;
        int32_t offset_y;
        uint32_t middle_y;
        int32_t zoom;
        uint32_t middle_x;
        int32_t draw_width;
        int32_t draw_height;
        uint32_t x;
        uint32_t y;

        scratch->number = place_x;
        scratch->place_y = place_y;

        away = (now > 0x100) ? 0x140 - (uint32_t)now : (uint32_t)now;
        growth = away * 4;
        scratch->growth = growth;

        half_growth = ShuffleEffect_Half((int32_t)growth);
        factor = 0x100 - growth;

        product = (place_x - center_x) * factor;
        scratch->cards.factor = factor;
        scratch->number = 0;

        offset_x = ShuffleEffect_Div256((int32_t)product);
        product = (place_y - 0x12c) * factor;
        offset_y = ShuffleEffect_Div256((int32_t)product);

        middle_y = 0x12c + (uint32_t)offset_y;
        zoom = half_growth + 0x80;

        product = (uint32_t)zoom * scratch->width;
        scratch->size[0] = (uint32_t)ShuffleEffect_Div256((int32_t)product);

        product = (uint32_t)zoom * scratch->height;
        scratch->size[1] = (uint32_t)ShuffleEffect_Div256((int32_t)product);

        middle_x = center_x + (uint32_t)offset_x;

        ShuffleEffect_Load(self, scratch);

        draw_width = (int32_t)scratch->size[0];
        draw_height = (int32_t)scratch->size[1];
        x = middle_x - (uint32_t)ShuffleEffect_Half(draw_width);
        y = middle_y - (uint32_t)ShuffleEffect_Half(draw_height);
        growth = scratch->growth;

        picture = ShuffleEffect_Picture(self, scratch->number);

        return ShuffleEffect_DrawScaled(dst, picture, x, y, growth, scratch->size);
    }
}
