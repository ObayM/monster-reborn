/* Duel start, duel end and click effects */
#include "../types/asset_list.h"
#include "../types/game.h"
#include "../pictures.h"
#include "../types/screen_effect.h"
#include "../types/screen_object.h"

/* constructor: builds the Layout sub-object at +0x14, resets the shared transition, and loads duel/effect/duelstart.txt through it */
GAME_FN(0x4516a0, THISCALL, uint32_t, DuelStartEffect_Construct, (uint8_t *self)) {
    Layout *layout = (Layout *)(self + 0x14);
    uint8_t alloc_file = 0;
    uint8_t alloc_prefix = 0;
    uint32_t joined[4];   /* the joined String, passed by value */
    uint32_t strings[8];  /* strings[4..7] the file name, strings[0..3] the folder prefix */
    uint32_t file;
    uint32_t prefix;
    uint8_t *transition;
    uint8_t *text;
    uint8_t users;

    CALL(ScreenObject_Construct, self, 2);
    FIELD(uint32_t, self, 0x10) = 0;

    CALL(AssetList_Construct, layout);
    layout->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    layout->name.alloc = 0;
    CALL(String_Tidy, &layout->name, 0);
    layout->list.vtbl = ADDR(Layout_Vtable);
    ((ScreenObject *)self)->vtbl = ADDR(DuelStartEffect_Vtable);

    transition = (uint8_t *)DuelTransition_Instance;
    if (transition != 0 && transition[4] == 0) {
        transition[5] = 1;
        FIELD(uint32_t, (uint8_t *)DuelTransition_Instance, 8) = 0;
        FIELD(uint32_t, (uint8_t *)DuelTransition_Instance, 0x10) = 0x20;
    }

    file = CALL(String_Construct, &strings[4], (const char *)STR(0x5ebd64, "duel/effect/duelstart.txt"), &alloc_file);
    prefix = CALL(String_Construct, &strings[0], (const char *)STR(0x5eb5e0, "Mege/y/"), &alloc_prefix);
    CALL(String_Concat, joined, prefix, file);

    VCALL(layout, ASSETLIST_LOAD_FROM_FILE, joined[0], joined[1], joined[2], joined[3]);

    text = (uint8_t *)strings[1];
    if (text != 0) {
        users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }
    strings[1] = 0;
    strings[2] = 0;
    strings[3] = 0;

    text = (uint8_t *)strings[5];
    if (text != 0) {
        users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }
    return (uint32_t)self;
}

GAME_DELETE(0x451810, DuelStartEffect_Delete, DuelStartEffect_Destruct)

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

GAME_FN(0x451830, THISCALL, uint32_t, DuelStartEffect_Destruct, (uint8_t *self)) {
    Layout_Destruct((Layout *)(self + 0x14));
    return CALL(ScreenObject_Destruct, self);
}

/* plays a sound the first frame, then advances the timer at +0x10 by 8 */
GAME_FN(0x451950, THISCALL, void, DuelStartEffect_Update, (uint8_t *self)) {
    if (FIELD(int32_t, self, 0x10) == 0) {
        CALL(Sound_Play, 0x10000004, 0);
    }
    FIELD(int32_t, self, 0x10) = FIELD(int32_t, self, 0x10) + 8;
}

/* the effect, as far as drawing it goes */
typedef struct DuelStartEffect {
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint8_t unknown_05[0x0b];
    int32_t time;               /* 0x10 */
    Layout pictures;            /* 0x14 */
} DuelStartEffect;

/* value / 256 and value / 2, rounded toward zero */
static int32_t Div256(int32_t value) {
    return (int32_t)((uint32_t)value + ((uint32_t)(value >> 31) & 0xffu)) >> 8;
}

static int32_t Div2(int32_t value) {
    return (int32_t)((uint32_t)value - (uint32_t)(value >> 31)) >> 1;
}

/* draws the whole screen layer under the effect's picture, which closes in on the middle and leaves */
GAME_FN(0x451980, THISCALL, void, DuelStartEffect_Draw, (DuelStartEffect *self, uint32_t dst))
{
    /* slots of the original's own frame that keep values across the calls below */
    uint8_t *frame = (uint8_t *)guest_frame();
    DuelStartEffect **kept = (DuelStartEffect **)(frame + 0x18);
    int32_t *number = (int32_t *)(frame + 0x28);
    int32_t *width = (int32_t *)(frame + 0x10);
    int32_t *height = (int32_t *)(frame + 0x14);
    int32_t *size = (int32_t *)(frame + 0x1c);

    /* the third layer, made the size of the screen when first asked for */
    Game *game = Game_Instance;
    SharedRef *layer = &game->stage.layers[2];
    void *old_surface = layer->obj;
    *kept = self;
    if (old_surface == NULL) {
        uint32_t made = CALL(Surface_MakeNew);
        VCALL(layer, 4);
        if (made) {
            layer->obj = (void *)made;
            layer->prev = layer;
            layer->next = layer;
        }
        VCALL(layer->obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
        ((Surface *)layer->obj)->keep_pixels = 1;
    }
    {
        void *surface = layer->obj;
        VCALL(dst, SURFACE_DRAW, surface, 0, 0, 0, 0, 0);
    }

    int32_t time = self->time;
    int32_t scale;
    int32_t alpha;

    if (time < 0x40) {
        uint32_t index = ((uint32_t)time * 2u) & 0x1ffu;
        int32_t cosine = (int32_t)GAME_VAR(uint32_t, ADDR(Math_Cosines) + index * 4u);
        int32_t quarter = Div256(cosine);
        quarter = Div2(quarter);
        scale = (int32_t)((uint32_t)quarter + 0x100u);
    } else {
        scale = 0x100;
    }

    if (time < 0x40) {
        uint32_t index = ((uint32_t)time * 2u - 0x80u) & 0x1ffu;
        alpha = (int32_t)GAME_VAR(uint32_t, ADDR(Math_Cosines) + index * 4u) >> 8;
    } else if (time <= 0x100) {
        alpha = 0x100;
    } else {
        uint32_t index = ((uint32_t)time * 2u) & 0x1ffu;
        alpha = (int32_t)GAME_VAR(uint32_t, ADDR(Math_Cosines) + index * 4u) >> 8;
    }

    Layout *pictures = &self->pictures;

    {
        void *picker = self->pictures.list.ref.obj;
        *number = 0;
        VCALL(picker, 0, number);
    }

    int32_t index = *number;
    VCALL(pictures, 8, index, 0xffffffffu);
    FIELD(int32_t *, pictures, 0x28)[index] = 0;

    uint32_t image = (uint32_t)((OwnedPtr *)pictures->list.images.first)[index].ptr;
    VCALL(image, SURFACE_GET_SIZE, width, height);

    void *picker = self->pictures.list.ref.obj;
    int32_t scaled_width = Div256((int32_t)((uint32_t)*width * (uint32_t)scale));
    *number = 0;
    size[0] = scaled_width;
    int32_t scaled_height = Div256((int32_t)((uint32_t)*height * (uint32_t)scale));
    size[1] = scaled_height;

    VCALL(picker, 0, number);
    index = *number;
    VCALL(pictures, 8, index, 0xffffffffu);
    FIELD(int32_t *, pictures, 0x28)[index] = 0;

    int32_t across = size[0];
    int32_t down = size[1];
    uint32_t x = 400u - (uint32_t)Div2(across);
    uint32_t y = 300u - (uint32_t)Div2(down);

    index = *number;
    uint32_t shown = (uint32_t)((OwnedPtr *)pictures->list.images.first)[index].ptr;

    VCALL(dst, SURFACE_DRAW_FADED, shown, x, y, alpha, 0, size, 0);

    DuelStartEffect *effect = *kept;
    if (effect->time >= 0x140) {
        effect->active = 0;
        uint32_t transition = DuelTransition_Instance;
        if (transition) FIELD(uint8_t, transition, 5) = 0;
    }
}

/* constructor: sets up a duel-end effect object, loads "duel/effect/duelend.txt" with "Mege/y/", then plays a sound */
GAME_FN(0x451b80, THISCALL, uint32_t, DuelEndEffect_Construct, (uint8_t *self, uint32_t result, uint32_t start_progress)) {
    String file;
    String prefix;
    uint32_t full[4];
    uint8_t unused_alloc;
    uint32_t slot;
    Layout *layout;

    CALL(ScreenObject_Construct, self, 2);
    layout = (Layout *)(self + 0x1c);
    FIELD(uint32_t, self, 0x18) = result;
    FIELD(uint32_t, self, 0x10) = start_progress;
    FIELD(uint8_t, self, 0x14) = 1;
    slot = (uint32_t)(uintptr_t)layout;    /* the allocator the file string is built with */
    CALL(AssetList_Construct, layout);
    layout->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    layout->name.alloc = (uint8_t)result;
    CALL(String_Tidy, &layout->name, 0);
    layout->list.vtbl = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0) = ADDR(DuelEndEffect_Vtable);
    uint32_t file_string = CALL(String_Construct, &file, STR(0x5ebd80, "duel/effect/duelend.txt"), &slot);
    uint32_t prefix_string = CALL(String_Construct, &prefix, STR(0x5eb5e0, "Mege/y/"), &unused_alloc);
    CALL(String_Concat, full, prefix_string, file_string);
    VCALL(layout, ASSETLIST_LOAD_FROM_FILE, full[0], full[1], full[2], full[3]);
    CALL(String_Tidy, &prefix, 1);
    char *text = file.text;
    if (text != 0) {
        uint8_t users = FIELD(uint8_t, text - 1, 0);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            FIELD(uint8_t, text - 1, 0) = (uint8_t)(users - 1);
        }
    }
    if (DuelTransition_Instance != 0 && FIELD(uint8_t, DuelTransition_Instance, 4) == 0) {
        FIELD(uint8_t, DuelTransition_Instance, 5) = 1;
        FIELD(uint32_t, DuelTransition_Instance, 8) = 0;
        FIELD(uint32_t, DuelTransition_Instance, 0x10) = 0x20;
    }
    CALL(Sound_Play, (result == 0) ? 0x20000009 : 0x2000000a, 0xf);
    return (uint32_t)self;
}

GAME_DELETE(0x451d00, DuelEndEffect_Delete, DuelEndEffect_Destruct)

GAME_FN(0x451d20, THISCALL, uint32_t, DuelEndEffect_Destruct, (uint8_t *self)) {
    Layout_Destruct((Layout *)(self + 0x1c));
    return CALL(ScreenObject_Destruct, self);
}

/* advances the progress at [this+0x10] by 4 until it reaches 0x200, then clears the byte flag at [this+0x14] */
GAME_FN(0x451e40, THISCALL, uint32_t, DuelEndEffect_Update, (uint8_t *self)) {
    uint32_t progress = FIELD(uint32_t, self, 0x10);
    if (progress == 0x200) {
        FIELD(uint8_t, self, 0x14) = 0;
        return 0x200;
    }
    progress += 4;
    FIELD(uint32_t, self, 0x10) = progress;
    return progress;
}

typedef struct GfxSub {
    uint32_t vtbl;    /* 0x00 */
    uint32_t device;  /* 0x04 */
    uint32_t next;    /* 0x08 */
    uint32_t prev;    /* 0x0c */
} GfxSub;
_Static_assert(offsetof(GfxSub, vtbl) == 0x00 && offsetof(GfxSub, device) == 0x04 &&
               offsetof(GfxSub, next) == 0x08 && offsetof(GfxSub, prev) == 0x0c, "GfxSub");

typedef struct GfxRoot {
    uint8_t pad_000[0x3b0];
    GfxSub sub;       /* 0x3b0 */
} GfxRoot;
_Static_assert(offsetof(GfxRoot, sub) == 0x3b0, "GfxRoot");

typedef struct Obj {
    uint8_t  pad_000[0x04];
    uint8_t  flag04;       /* 0x04 */
    uint8_t  pad_005[0x0b];
    uint32_t field10;      /* 0x10 */
    uint32_t pad_014;      /* 0x14 */
    uint32_t field18;      /* 0x18 */
    uint32_t inner_vtbl;   /* 0x1c */
    uint8_t  pad_020[0x24];
    uint32_t arr44;        /* 0x44 */
    uint8_t  pad_048[0x24];
    uint32_t field6c;      /* 0x6c */
    uint8_t  pad_070[0x0c];
    uint32_t arr7c;        /* 0x7c */
} Obj;
_Static_assert(offsetof(Obj, flag04) == 0x04 && offsetof(Obj, field10) == 0x10 &&
               offsetof(Obj, field18) == 0x18 && offsetof(Obj, inner_vtbl) == 0x1c &&
               offsetof(Obj, arr44) == 0x44 && offsetof(Obj, field6c) == 0x6c &&
               offsetof(Obj, arr7c) == 0x7c, "Obj");

/* lazily creates the display device, prepares the render target for this object and blits an entry */
GAME_FN(0x451e60, THISCALL, uint32_t, DuelEndEffect_Draw, (Obj *self, void *iface))
{
    GfxRoot *root = (GfxRoot *)Game_Instance;

    if (root->sub.device == 0) {
        uint32_t created = CALL(Surface_MakeNew);
        uint32_t sub_vt = root->sub.vtbl;
        CALL_THIS(((uint32_t *)sub_vt)[1], &root->sub);
        if (created != 0) {
            root->sub.device = created;
            root->sub.prev = (uint32_t)&root->sub;
            root->sub.next = (uint32_t)&root->sub;
        }
        Surface *device = (Surface *)root->sub.device;
        VCALL(device, SURFACE_CREATE_CLEARED, 800, 600, 0);
        device = (Surface *)root->sub.device;
        device->keep_pixels = 1;
    }

    Surface *device = (Surface *)root->sub.device;
    VCALL(iface, SURFACE_DRAW, device, 0, 0, 0, 0, 0);

    int32_t progress = (int32_t)self->field10;
    int32_t fade;
    if (progress < 0x80) {
        fade = Math_Cosines[((uint32_t)progress - 0x80u) & 0x1ffu] >> 8;
    } else if (progress <= 0x200) {
        fade = 0xff;
    } else if (progress < 0x280) {
        fade = Math_Cosines[(uint32_t)progress & 0x1ffu] >> 8;
    } else {
        fade = 0;
        self->flag04 = 0;
    }

    uint32_t slot_addr = (uint32_t)((uint8_t *)guest_frame() + 0x14);
    *(uint32_t *)slot_addr = self->field18;

    uint32_t outobj = self->field6c;
    CALL_THIS(((uint32_t *)(*(uint32_t *)outobj))[0], (void *)outobj, slot_addr);

    uint32_t r = *(uint32_t *)slot_addr;
    CALL_THIS(((uint32_t *)self->inner_vtbl)[2], (uint8_t *)self + 0x1c, r, 0xffffffffu);

    r = *(uint32_t *)slot_addr;
    *(uint32_t *)(self->arr44 + r * 4) = 0;

    r = *(uint32_t *)slot_addr;
    uint32_t surf = *(uint32_t *)(self->arr7c + r * 8 + 4);
    return VCALL(iface, SURFACE_DRAW_ALIGNED, surf, 400, 300, 0, (uint32_t)fade);
}

/* a click animation shown at one spot on the duelling field (vtable ClickEffect_Vtable) */
typedef struct ClickEffect {
    ScreenObject object;    /* 0x00 */
    uint32_t unknown_10;    /* 0x10 */
    uint32_t x;             /* 0x14 */
    uint32_t y;             /* 0x18 */
} ClickEffect;

/* constructor: calls base init with 4, then sets vtable and fields */
GAME_FN(0x451f70, THISCALL, uint32_t *, ClickEffect_Construct, (ClickEffect *self, uint32_t x, uint32_t y)) {
    CALL(ScreenObject_Construct, &self->object, 4);
    self->x = x;
    self->unknown_10 = 0;
    self->object.vtbl = ADDR(ClickEffect_Vtable);
    self->y = y;
    self->object.layer = 0xf00;
    return (uint32_t *)self;
}

static int32_t Sar32(int32_t value, unsigned count) {
    uint32_t bits = (uint32_t)value;
    if (bits & 0x80000000u) {
        return (int32_t)((bits >> count) | (~0u << (32u - count)));
    }
    return (int32_t)(bits >> count);
}

/* draws the growing, fading click mark */
GAME_FN(0x451fb0, THISCALL, void, ClickEffect_Draw, (ScreenEffect *self, uint32_t target)) {
    uint32_t pictures = ClickEffect_Pictures;
    if (pictures == 0) {
        return;
    }

    struct {
        uint8_t unused[8];
        uint32_t slot;          /* 0x08 */
        int32_t width;          /* 0x0c */
        int32_t height;         /* 0x10 */
        int32_t size[2];        /* 0x14 */
    } *scratch = (void *)guest_frame();

    int32_t time = self->time;
    int32_t alpha = Sar32(Math_Cosines[(time / 2) & 0x1ff], 8);
    if (alpha > 0xff) {
        alpha = 0xff;
    }
    uint32_t scale = (uint32_t)time << 8;

    uint32_t pool = FIELD(uint32_t, (void *)pictures, 0x50);
    scratch->slot = 0;
    VCALL((void *)pool, 0, &scratch->slot);
    uint32_t slot = scratch->slot;
    VCALL((void *)pictures, 0x08, slot, 0xffffffffu);

    uint32_t slot_flags = FIELD(uint32_t, (void *)pictures, 0x28);
    slot = scratch->slot;
    FIELD(uint32_t, (void *)slot_flags, slot * 4) = 0;

    uint32_t entries = FIELD(uint32_t, (void *)pictures, 0x60);
    uint32_t picture = FIELD(uint32_t, (void *)entries, slot * 8 + 4);
    VCALL((void *)picture, 0x38, &scratch->width, &scratch->height);
    int32_t width = scratch->width;
    int32_t height = scratch->height;
    uint32_t scaled_width = (uint32_t)width * scale;
    uint32_t scaled_height = (uint32_t)height * scale;

    pictures = ClickEffect_Pictures;
    scratch->slot = 0;
    int32_t draw_width = Sar32((int32_t)scaled_width, 16);
    int32_t draw_height = Sar32((int32_t)scaled_height, 16);
    scratch->size[0] = draw_width;
    scratch->size[1] = draw_height;

    pool = FIELD(uint32_t, (void *)pictures, 0x50);
    VCALL((void *)pool, 0, &scratch->slot);
    slot = scratch->slot;
    VCALL((void *)pictures, 0x08, slot, 0xffffffffu);

    slot_flags = FIELD(uint32_t, (void *)pictures, 0x28);
    slot = scratch->slot;
    FIELD(uint32_t, (void *)slot_flags, slot * 4) = 0;

    /* volatile: both are read before either is used */
    int32_t pic_width = *(volatile int32_t *)&scratch->size[0];
    int32_t pic_height = *(volatile int32_t *)&scratch->size[1];
    uint32_t top = FIELD(uint32_t, self, 0x18) - (uint32_t)(pic_height / 2);
    uint32_t left = FIELD(uint32_t, self, 0x14) - (uint32_t)(pic_width / 2);

    entries = FIELD(uint32_t, (void *)pictures, 0x60);
    picture = FIELD(uint32_t, (void *)entries, slot * 8 + 4);
    VCALL((void *)target, 0x20, picture, left, top, alpha, 0, scratch->size, 0);
}
