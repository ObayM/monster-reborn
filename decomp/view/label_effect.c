/* Text made with the layer font */
#include "../types/asset_list.h"
#include "../types/image_list.h"
#include "../pictures.h"

/* builds the label: a screen object with its own layout of pictures, loaded from the layer font file */
GAME_FN(0x455d90, THISCALL, uint32_t, SpinLabel_Construct, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    Layout *layout = (Layout *)(self + 0x14);
    uint32_t path[4];

    CALL(ScreenObject_Construct, self, 4);
    FIELD(uint32_t, self, 0x10) = 0;
    CALL(AssetList_Construct, layout);

    uint8_t alloc = ORIG_STACK(uint8_t, 0x12);
    layout->list.images.alloc = alloc;
    layout->list.images.first = NULL;
    layout->list.images.last = NULL;
    layout->list.images.end = NULL;
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    layout->name.alloc = alloc;
    String_Reset(&layout->name);
    layout->list.vtbl = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0x00) = ADDR(SpinLabel_Vtable);

    uint32_t file = CALL(String_Construct, frame + 0x2c, STR(0x5ebdf8, "duel/effect/layerfont.txt"), frame + 0x12);
    uint32_t base = CALL(String_Construct, frame + 0x1c, STR(0x5eb5e0, "Mege/y/"), frame + 0x13);
    CALL(String_Concat, path, base, file);
    uint32_t load = GAME_VAR(uint32_t, ADDR(Layout_Vtable));
    CALL_THIS(load, layout, path[0], path[1], path[2], path[3]);

    CALL(String_Tidy, frame + 0x1c, 1);
    char *text = FIELD(char *, frame, 0x30);
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = count - 1;
        }
    }

    return (uint32_t)self;
}

GAME_DELETE(0x455eb0, SpinLabel_Delete, SpinLabel_Destruct)

/* Tears a SpinLabel down: releases the layout's name and its loaded pictures, then the base parts. */
GAME_FN(0x455ed0, THISCALL, uint32_t, SpinLabel_Destruct, (uint8_t *self)) {
    Layout *layout = (Layout *)(self + 0x14);

    uint32_t text = FIELD(uint32_t, self, 0x94);
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }
    FIELD(uint32_t, self, 0x94) = 0;
    FIELD(uint32_t, self, 0x98) = 0;
    FIELD(uint32_t, self, 0x9c) = 0;

    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);

    uint32_t first = FIELD(uint32_t, self, 0x74);
    uint32_t last = FIELD(uint32_t, self, 0x78);
    uint32_t entry;
    for (entry = first; entry != last; entry += 8) {
        CALL(OwnedPtr_Delete, (OwnedPtr *)entry, 0);
    }
    FIELD(uint32_t, self, 0x78) = first;

    for (entry = FIELD(uint32_t, self, 0x74); entry != first; entry += 8) {
        CALL(OwnedPtr_Delete, (OwnedPtr *)entry, 0);
    }

    uint32_t images = FIELD(uint32_t, self, 0x74);
    CALL(Mem_Free, images);
    FIELD(uint32_t, self, 0x74) = 0;
    FIELD(uint32_t, self, 0x78) = 0;
    FIELD(uint32_t, self, 0x7c) = 0;

    CALL(AssetList_Destruct, layout);
    return CALL(ScreenObject_Destruct, self);
}

static int32_t sar8(int32_t value) {
    return (int32_t)(((uint32_t)value >> 8) | ((value < 0) ? 0xff000000u : 0u));
}

/* loads picture 0 by way of a slot in the original's frame and notes that it was just used */
static uint32_t load_picture(ImageList *pictures, int *slot)
{
    *slot = 0;
    VCALL(pictures->ref.obj, 0, slot);
    int i = *slot;
    VCALL(pictures, ASSETLIST_USE, i, -1);
    ((int *)((AssetList *)pictures)->age.data)[i] = 0;
    return (uint32_t)((OwnedPtr *)pictures->images.first)[i].ptr;
}

/* turns the label and draws its picture, scaled up and down by the turn */
GAME_FN(0x455ff0, THISCALL, uint32_t, SpinLabel_Draw, (uint8_t *self, uint32_t dst))
{
    struct {
        uint8_t unused_00[0x0c];
        int slot;
        int height;
        int width;
    } *frame = (void *)guest_frame();
    ImageList *pictures = (ImageList *)(self + 0x14);

    frame->slot = 0;
    FIELD(uint32_t, self, 0x10) = (FIELD(uint32_t, self, 0x10) + 4) & 0xff;
    VCALL(pictures->ref.obj, 0, &frame->slot);
    int i = frame->slot;
    VCALL(pictures, ASSETLIST_USE, i, -1);
    ((int *)((AssetList *)pictures)->age.data)[i] = 0;
    PICTURE_SIZE((uint32_t)((OwnedPtr *)pictures->images.first)[i].ptr, &frame->width, &frame->height);

    uint32_t counter = FIELD(uint32_t, self, 0x10);
    int scale = 0x100;
    if (counter < 0x40)
        scale = sar8(EASE(counter * 2 - 0x80));
    else if (counter > 0xc0)
        scale = sar8(EASE(counter * 2 + 0x80));

    uint32_t drawn = load_picture(pictures, &frame->slot);
    return DRAW_FADED(dst, drawn, 0x314 - frame->width, 0x24c - frame->height, scale, 0, 0);
}

/* constructs a duel effect layer object and initializes its strings */
GAME_FN(0x456100, THISCALL, uint32_t, LayerLabel_Construct, (uint8_t *self)) {
    struct {
        String prefix;
        String file;
    } names;
    uint8_t allocs[2];
    uint32_t path[4];       /* the two joined, passed on to the loader by value */
    CALL(ScreenObject_Construct, self, 4);

    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x14) = 0;

    CALL(AssetList_Construct, self + 0x18);

    uint8_t alloc_byte = ORIG_STACK(uint8_t, 0x12);
    allocs[0] = alloc_byte;
    allocs[1] = ORIG_STACK(uint8_t, 0x13);

    /* empty the layout's picture vector, its load options and its name */
    Layout *layout = (Layout *)(self + 0x18);
    layout->list.images.alloc = alloc_byte;
    layout->list.images.first = NULL;
    layout->list.images.last = NULL;
    layout->list.images.end = NULL;
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    layout->name.alloc = alloc_byte;
    String_Reset(&layout->name);
    layout->list.vtbl = ADDR(Layout_Vtable);

    FIELD(uint32_t, self, 0) = ADDR(LayerLabel_Vtable);

    uint32_t file = CALL(String_Construct, &names.file, STR(0x5ebdf8, "duel/effect/layerfont.txt"), &allocs[0]);
    uint32_t prefix = CALL(String_Construct, &names.prefix, STR(0x5eb5e0, "Mege/y/"), &allocs[1]);

    CALL(String_Concat, path, prefix, file);

    {
        uint32_t load = FIELD(uint32_t, layout->list.vtbl, ASSETLIST_LOAD_FROM_FILE);
        uint32_t path0 = path[0];
        uint32_t path1 = path[1];
        uint32_t path2 = path[2];
        uint32_t path3 = path[3];
        CALL_THIS(load, &layout->list, path0, path1, path2, path3);
    }

    CALL(String_Tidy, &names.prefix, 1);

    uint32_t text = (uint32_t)names.file.text;
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t users_count = *users;
        if (users_count == 0 || users_count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(users_count - 1);
        }
    }

    return (uint32_t)self;
}

GAME_DELETE(0x456220, LayerLabel_Delete, LayerLabel_Destruct)

/* Releases the label's text and picture list, then tears down the base objects. */
GAME_FN(0x456240, THISCALL, uint32_t, LayerLabel_Destruct, (uint8_t *self)) {
    Layout *layout = (Layout *)(self + 0x18);
    if (layout->name.text) {
        uint8_t *users = (uint8_t *)layout->name.text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
    String_Reset(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &layout->list, 0x7fffffff);

    Vector *images = &layout->list.images;
    OwnedPtr *first = (OwnedPtr *)images->first;
    OwnedPtr *last = (OwnedPtr *)images->last;
    for (OwnedPtr *picture = first; picture != last; picture++)
        CALL(OwnedPtr_Delete, picture, 0);
    images->last = (uint8_t *)first;
    for (OwnedPtr *picture = (OwnedPtr *)images->first; picture != first; picture++)
        CALL(OwnedPtr_Delete, picture, 0);

    CALL(Mem_Free, FIELD(uint32_t, images, 4));
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
    CALL(AssetList_Destruct, &layout->list);
    return CALL(ScreenObject_Destruct, self);
}

static uint32_t sar16(uint32_t value)
{
    return (value >> 16) | ((value & 0x80000000u) ? 0xffff0000u : 0u);
}

/* Advances the label's slide and draws its picture once the slide passes the threshold. */
GAME_FN(0x456360, THISCALL, uint32_t, LayerLabel_Draw, (uint8_t *self, uint32_t canvas))
{
    volatile uint32_t slot;
    volatile uint32_t height = ORIG_STACK(uint32_t, 0x0c);
    volatile uint32_t width = ORIG_STACK(uint32_t, 0x10);
    uint32_t waiting = 0;
    if (CALL(Net_IsWaiting) && !CALL(DuelField_IsBusy))
        waiting = 1;
    FIELD(uint32_t, self, 0x10) = waiting;

    int32_t slide = FIELD(int32_t, self, 0x14);
    if (waiting) {
        if (slide < 0x100)
            FIELD(int32_t, self, 0x14) = slide + 4;
    } else if (slide > 0) {
        FIELD(int32_t, self, 0x14) = slide - 4;
    }
    slide = FIELD(int32_t, self, 0x14);
    if (slide <= 0xe0)
        return slide;

    uint32_t angle = slide * 8u - 0x700u;
    ImageList *pictures = (ImageList *)(self + 0x18);
    uint32_t loader = (uint32_t)pictures->ref.obj;
    slot = 1;
    VCALL(loader, 0, &slot);
    int number = slot;
    VCALL(pictures, ASSETLIST_USE, number, -1);
    ((int *)((AssetList *)pictures)->age.data)[number] = 0;
    PICTURE_SIZE((uint32_t)((OwnedPtr *)pictures->images.first)[number].ptr, &width, &height);

    loader = (uint32_t)pictures->ref.obj;
    uint32_t center = GAME_VAR(uint32_t, 0x5db570);
    slot = 1;
    uint32_t cosine = EASE((int32_t)angle / 2 - 0x80);
    VCALL(loader, 0, &slot);
    number = slot;
    VCALL(pictures, ASSETLIST_USE, number, -1);
    ((int *)((AssetList *)pictures)->age.data)[number] = 0;

    uint32_t x = center - (int32_t)width / 2;
    uint32_t y = sar16((height + 0x10) * cosine) - height;
    void *drawn = ((OwnedPtr *)pictures->images.first)[number].ptr;
    return VCALL(canvas, 0x4c, drawn, x, y, 0, 0, 0);
}
