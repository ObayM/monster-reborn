/* The Exodia win animation */
#include "../types/asset_list.h"
#include "../types/image_list.h"
#include "../pictures.h"
#include "../types/screen_object.h"
#include "../types/surface.h"

/* the spark animation around an Exodia piece: where it sits, how far it has got, and the duel object it belongs to */
struct ExodiaSpark {
    ScreenObject base;      /* 0x00 */
    uint32_t tick;          /* 0x10  the frame of the animation being shown */
    uint32_t x;             /* 0x14 */
    uint32_t y;             /* 0x18 */
    void *state;            /* 0x1c */
};

/* constructor: base setup, then the anchor position, layer and state pointer */
GAME_FN(0x453a10, THISCALL, void *, ExodiaSpark_Construct, (struct ExodiaSpark *self, uint32_t state, uint32_t x, uint32_t y)) {
    CALL(ScreenObject_Construct, self, 2);

    self->x = x;
    self->y = y;
    self->base.layer = y;
    self->tick = 0;
    self->state = (void *)(uintptr_t)state;
    self->base.vtbl = ADDR(ExodiaSpark_Vtable);

    return self;
}

/* what the animation calls pass back and forth on the stack: a slot index, the picture's size,
 * then the piece of the picture strip to show */
struct SparkJob {
    uint32_t index;         /* 0x00 */
    uint32_t width;         /* 0x04 */
    uint32_t height;        /* 0x08 */
    uint32_t left;          /* 0x0c */
    uint32_t top;           /* 0x10 */
    uint32_t right;         /* 0x14 */
    uint32_t bottom;        /* 0x18 */
};

/* hands the job to the state's queue, then clears the table entry for the slot it got back */
static uint32_t Spark_Submit(void *state, struct SparkJob *job) {
    VCALL(FIELD(void *, state, 0x50), 0, job);
    uint32_t slot = job->index;
    VCALL(state, 8, slot, 0xffffffffu);
    slot = job->index;
    ((uint32_t *)FIELD(void *, state, 0x28))[slot] = 0;
    return job->index;
}

/* shows the current frame of the spark's picture strip at its position, then steps the counter;
 * the spark switches itself off once the last frame has been shown */
GAME_FN(0x453a50, THISCALL, uint32_t, ExodiaSpark_Draw, (struct ExodiaSpark *self, void *param)) {
    struct SparkJob *job = (struct SparkJob *)((uint8_t *)guest_frame() + 0x10); /* local 7-dword struct at original esp+0x10 */
    void *state = self->state;
    job->index = 1;
    uint32_t frames = FIELD(uint32_t, FIELD(void *, state, 8), 0xc);
    uint32_t slot = Spark_Submit(state, job);

    void *picture = ((void **)FIELD(void *, state, 0x60))[slot * 2 + 1];
    VCALL(picture, 0x38, &job->width, &job->height);

    uint32_t tick = self->tick;
    int32_t frame_width = (int32_t)job->width / (int32_t)frames;

    state = self->state;
    job->top = 0;
    job->index = 1;
    job->width = (uint32_t)frame_width;
    job->bottom = job->height;
    job->left = tick * (uint32_t)frame_width;
    job->right = (tick + 1) * (uint32_t)frame_width;
    Spark_Submit(state, job);

    uint32_t y = self->y - job->height;
    uint32_t x = self->x - (uint32_t)((int32_t)job->width / 2);
    picture = ((void **)FIELD(void *, state, 0x60))[job->index * 2 + 1];
    VCALL(param, 8, picture, x, y, &job->left, 0, 0);

    uint32_t next = self->tick + 1;
    self->tick = next;
    self->base.active = (int32_t)next < (int32_t)frames;
    return next;
}

/* Constructs the Exodia effect object, creating the shared card picture lists the first time. */
GAME_FN(0x453b60, THISCALL, uint8_t *, ExodiaEffect_Construct, (uint8_t *self))
{
    uint32_t name[4] = {0};     /* a std::string passed by value */
    uint8_t *gf = (uint8_t *)guest_frame();
    void **this_slot = (void **)(gf + 0x14);    /* where the original noted the this pointer of each call */
    void **result_slot = (void **)(gf + 0x1c);
    uint32_t *pair_slot = (uint32_t *)(gf + 0x20);

    *(void **)(gf + 0x18) = self;
    CALL(ScreenObject_Construct, self, 2);

    *(uint32_t *)(self + 0x10) = 0xfffffffc;
    *(uint8_t *)(self + 0x14) = 1;

    Layout *pictures = &FIELD(Layout, self, 0x18);
    *this_slot = pictures;
    CALL(ImageList_ConstructBase, pictures);

    CALL(Vector_Construct, &pictures->list.images);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = ORIG_STACK(uint8_t, 0x10);
    CALL(String_Tidy, &pictures->name, 0);

    pictures->list.vtbl = ADDR(Layout_Vtable);
    *(uint32_t *)(self + 0xa4) = ADDR(CardArt_Vtable);

    if (CardArt_Users++ == 0) {
        Layout *full = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        *this_slot = full;
        if (full != 0) {
            CALL(ImageList_Construct, full);
            CALL(Vector_ConstructWithAlloc, &full->name, gf + 0x10);
            full->list.vtbl = ADDR(Layout_Vtable);
        }
        CardArt_FullList = full;

        Layout *mini = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        *this_slot = mini;
        if (mini != 0) mini = (Layout *)CALL(Layout_Construct, mini);
        CardArt_MiniList = mini;

        *this_slot = name;
        CALL(String_Construct, name, STR(0x5eb89c, "Mege/card/list_card.txt"), gf + 0x11);
        CALL_THIS(VIRTUAL(CardArt_FullList, 0), CardArt_FullList, name[0], name[1], name[2], name[3]);

        *this_slot = name;
        CALL(String_Construct, name, STR(0x5eb884, "Mege/mini/list_card.txt"), gf + 0x12);
        CALL_THIS(VIRTUAL(CardArt_MiniList, 0), CardArt_MiniList, name[0], name[1], name[2], name[3]);

        uint32_t picture = CALL(ImageList_Get, CardArt_FullList, 0);
        CALL_THIS(VIRTUAL(picture, SURFACE_GET_SIZE), picture, ADDR(CardArt_FullWidth), ADDR(CardArt_FullHeight));

        picture = CALL(ImageList_Get, CardArt_MiniList, 0);
        CALL_THIS(VIRTUAL(picture, SURFACE_GET_SIZE), picture, ADDR(CardArt_MiniWidth), ADDR(CardArt_MiniHeight));
    }

    uint32_t *object_list = (uint32_t *)(self + 0xa8);
    *result_slot = object_list;
    CALL(Vector_ConstructWithAlloc, object_list + 1, gf + 0x13);
    *object_list = ADDR(ObjectList_Vtable);

    *this_slot = object_list;
    uint32_t *node = (uint32_t *)CALL(DwordMap_InsertUnique, ADDR(ObjectList_Set), gf + 0x28, this_slot);
    pair_slot[0] = node[0];
    pair_slot[1] = node[1];
    CALL(Pair_SetValueFlag, gf + 0x30, pair_slot, pair_slot + 1);

    *(uint32_t *)self = ADDR(ExodiaEffect_Vtable);

    uint8_t *transition = (uint8_t *)DuelTransition_Instance;
    if (transition != 0 && transition[4] == 0) {
        transition[5] = 1;
        *(uint32_t *)(transition + 8) = 0;
        *(uint32_t *)(transition + 0x10) = 0x20;
    }

    uint32_t file = CALL(String_Construct, gf + 0x48, STR(0x5ebde0, "duel/exodia/exodia.txt"), gf + 0x12);
    uint32_t folder = CALL(String_Construct, gf + 0x38, STR(0x5eb5e0, "Mege/y/"), gf + 0x11);

    *result_slot = name;
    CALL(String_Concat, name, folder, file);

    CALL_THIS(VIRTUAL(pictures, 0), pictures, name[0], name[1], name[2], name[3]);

    CALL(String_Tidy, gf + 0x38, 1);
    CALL(String_Tidy, gf + 0x48, 1);

    return self;
}

/* byte getter at offset 0x14 */
GAME_FN(0x453e10, THISCALL, uint8_t, Effect_IsBusyAt14, (uint8_t *self)) {
    return FIELD(uint8_t, self, 0x14);
}

GAME_DELETE(0x453e20, ExodiaEffect_Delete, ExodiaEffect_Destruct)

/* takes the object out of ObjectList_Set, drops its references, its share of the card art and its pictures */
GAME_FN(0x453e40, THISCALL, uint32_t, ExodiaEffect_Destruct, (uint8_t *self)) {
    uint32_t list = (uint32_t)(self + 0xa8);
    FIELD(uint32_t, self, 0xa8) = ADDR(ObjectList_Vtable);

    uint32_t key = list;
    uint32_t upper_slot, lower_slot, erase_slot;
    uint32_t *upper = (uint32_t *)CALL(DwordMap_FindUpper, ADDR(ObjectList_Set), &upper_slot, &key);
    uint32_t *lower = (uint32_t *)CALL(DwordMap_FindLower, ADDR(ObjectList_Set), &lower_slot, &key);
    uint32_t last = *upper;
    uint32_t first = *lower;
    uint32_t count = 0;
    CALL(Map_CountRange, first, last, &count);
    CALL(DwordMap_EraseRange, ADDR(ObjectList_Set), &erase_slot, first, last);

    Vector *refs = (Vector *)(list ? list + 4 : 0);
    uint8_t *item = refs->first;
    uint8_t *items_end = refs->last;
    while (item != items_end) {
        VCALL(item, 0, 0);
        item += sizeof(SharedRef);
    }
    CALL(Mem_Free, refs->first);
    refs->first = NULL;
    refs->last = NULL;
    refs->end = NULL;

    FIELD(uint32_t, self, 0xa4) = ADDR(CardArt_Vtable);
    if (--CardArt_Users == 0) {
        if (CardArt_FullList) {
            VCALL(CardArt_FullList, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        if (CardArt_MiniList) {
            VCALL(CardArt_MiniList, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }

    Layout *pictures = (Layout *)(self + 0x18);
    char *name = pictures->name.text;
    if (name) {
        uint8_t users = name[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, name - 1);
        else
            name[-1] = (uint8_t)(users - 1);
    }
    String_Reset(&pictures->name);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], pictures, 0x7fffffff);
    CALL(OwnVec_Erase, &pictures->list.images, pictures->list.images.first, pictures->list.images.last);
    CALL(OwnVec_Clear, &pictures->list.images);
    CALL(AssetList_Destruct, pictures);

    return CALL(ScreenObject_Destruct, self);
}

/* moves a position on by 4 */
GAME_FN(0x454000, THISCALL, void, ExodiaEffect_Update, (uint8_t *self)) {
    FIELD(uint32_t, self, 0x10) += 4;
}

/* the ending for holding all five pieces of Exodia */
typedef struct ExodiaEffect {
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint8_t unknown_05[0x0b];
    int32_t time;               /* 0x10 */
    uint8_t unknown_14;         /* 0x14  cleared when it's over */
    uint8_t unknown_15[3];
    Layout pictures;            /* 0x18  each one's second number is where it goes, as x * 1000 + y */
    uint8_t unknown_a4[8];
    Vector sparks;              /* 0xac  of SharedRef to ExodiaSpark */
} ExodiaEffect;
_Static_assert(offsetof(ExodiaEffect, pictures) == 0x18 && offsetof(ExodiaEffect, sparks) == 0xac, "ExodiaEffect");

/* where picture n of the animation goes, as x * 1000 + y */
#define Draw_SPOT(n) (((AssetEntry *)self->pictures.list.names)[n].priority)
#define PUT(dst, pic, x, y, part, size, clip) VCALL(dst, 0x4c, pic, x, y, part, size, clip)
#define SOUND(n) CALL(Sound_Play, n, 0)

static uint32_t picture_at(Layout *list, int n) { return picture(list, &n); }

static void measure(Layout *list, int n, int *w, int *h)
{
    uint32_t pic = picture_at(list, n);
    PICTURE_SIZE(pic, w, h);
}

static int clamp255(int a) { return a > 0xff ? 0xff : a < 0 ? 0 : a; }

/* the place of the k-th of five cards standing in a circle */
static void circle(int k, int *x, int *y)
{
    int angle = k * 0x200 / 5;
    *x = EASE(angle + 0x80) * 200 / 0x10000 + 400;
    *y = 300 - EASE(angle) * 200 / 0x10000;
}

static uint32_t card_picture(int k)
{
    int id = (uint16_t)CALL(Card_FromKind, GAME_VAR(uint16_t, ADDR(Exodia_EndingCards) + k * 4));
    return picture((void *)(uint32_t)CardArt_FullList, &id);
}

/* a set's two mirrored halves and its middle picture */
static void draw_set(ExodiaEffect *self, uint32_t dst, int set, int *w, int *h)
{
    Layout *list = &self->pictures;
    int at = Draw_SPOT(set * 3 + 4);
    uint32_t pic;
    measure(list, set * 3 + 4, w, h);
    pic = picture_at(list, set * 3 + 4);
    PUT(dst, pic, 400 - *w / 2 - at / 1000, at % 1000 - *h / 2, 0, 0, 0);
    pic = picture_at(list, set * 3 + 5);
    PUT(dst, pic, at / 1000 - *w / 2 + 400, at % 1000 - *h / 2, 0, 0, 0);
    at = Draw_SPOT(set * 3 + 3);
    measure(list, set * 3 + 3, w, h);
    pic = picture_at(list, set * 3 + 3);
    PUT(dst, pic, at / 1000 - *w / 2 + 400, at % 1000 - *h / 2, 0, 0, 0);
}

static void spawn_sparkle(Layout *list, int width, int x, int y, void **made)
{
    void *room = (void *)CALL(Mem_Alloc, 0x20);
    *made = 0;
    if (room) {
        uint32_t r = width ? CALL(Random_Next, ADDR(Rand_Twister)) % (uint32_t)width : 0;
        *made = (void *)CALL(ExodiaSpark_Construct, room, list, r - width / 2 + x, y);
    }
}

/* the five-pieces-of-Exodia ending: the cards appear in a circle and burn up, then the giant shows itself and attacks */
GAME_FN(0x454010, THISCALL, void, ExodiaEffect_Draw, (ExodiaEffect *self, uint32_t dst))
{
    uint32_t back = whole_screen(GAME_VAR(uint8_t *, ADDR(Game_Instance)) + 0x3a0);
    uint32_t shot = whole_screen(GAME_VAR(uint8_t *, ADDR(Game_Instance)) + 0x3b0);
    Layout *list = &self->pictures;
    int t = self->time, w, h;
    uint32_t pic;

    if (t < 0x13c) {
        DRAW_PART(dst, shot, 0, 0, 0, 0);
        int age = self->time * 0x10;
        measure(list, 0, &w, &h);
        for (int k = 0; k < 5; k++, age -= 0x400) {
            int x, y;
            circle(k, &x, &y);
            int alpha = clamp255(age);
            if (age == 0) SOUND(0x10000013 + k);
            pic = picture_at(list, 0);
            DRAW_FADED(dst, pic, x - w / 2, (0x100 - alpha) / 4 - h / 2 + y, alpha, 0, 0);
        }
        return;
    }
    t -= 0x13c;
    if (t < 0x80) {
        if (t == 0) SOUND(0x10000018);
        DRAW_PART(dst, shot, 0, 0, 0, 0);
        int burn = t * 2, at = Draw_SPOT(0);
        measure(list, 0, &w, &h);
        int card[2] = { GAME_VAR(int, ADDR(CardArt_FullWidth)) / 2, GAME_VAR(int, ADDR(CardArt_FullHeight)) / 2 };
        int edge = at % 1000;
        SharedRef first, second;
        for (int k = 0; k < 5; k++) {
            int x, y;
            circle(k, &x, &y);
            pic = card_picture(k);
            DRAW_PART(dst, pic, x - card[0] / 2, y - card[1] / 2, 0, card);
            struct rect part = { 0, h * burn / 256, w, h };
            pic = picture_at(list, 0);
            PUT(dst, pic, x - w / 2, y + part.top - h / 2, &part, 0, 0);
            if (edge < part.top && part.top < h - edge) {
                void *sparkle;
                Vector *sparks = &self->sparks;
                spawn_sparkle(list, card[0], x, y + part.top - h / 2, &sparkle);
                CALL(SharedRef_InitEffect, &first, 0, 0);
                CALL(SharedRef_Set, &first, sparkle);
                CALL(Vector_InsertEffectRef, sparks, sparks->last, &first);
                CALL(SharedRef_DestructEffect, &first);
                spawn_sparkle(list, card[0], x, y + part.top - h / 2, &sparkle);
                CALL(SharedRef_InitEffect, &second, 0, 0);
                CALL(SharedRef_Set, &second, sparkle);
                CALL(Vector_InsertEffectRef, sparks, sparks->last, &second);
                second.vtbl = ADDR(EffectRef_Vtable);
                CALL(SharedRef_Release, &second);
                second.vtbl = ADDR(BaseRef_Vtable);
            }
        }
        return;
    }
    t -= 0x80;
    if (t < 0x40) {
        DRAW_PART(dst, shot, 0, 0, 0, 0);
        measure(list, 0, &w, &h);
        int card[2] = { GAME_VAR(int, ADDR(CardArt_FullWidth)) / 2, GAME_VAR(int, ADDR(CardArt_FullHeight)) / 2 };
        for (int k = 0; k < 5; k++) {
            int x, y;
            circle(k, &x, &y);
            pic = card_picture(k);
            DRAW_PART(dst, pic, x - card[0] / 2, y - card[1] / 2, 0, card);
        }
        return;
    }
    t -= 0x40;
    if (t < 0x40) {
        if (t == 0) SOUND(0x10000019);
        DRAW_PART(dst, shot, 0, 0, 0, 0);
        int grow = t * 4;
        measure(list, 0, &w, &h);
        int cw = GAME_VAR(int, ADDR(CardArt_FullWidth)) / 2, ch = GAME_VAR(int, ADDR(CardArt_FullHeight)) / 2, fade = 0xff - grow;
        int card[2] = { cw / 2 * grow / 256 + cw, ch / 2 * grow / 256 + ch };
        for (int k = 0; k < 5; k++) {
            int x, y;
            circle(k, &x, &y);
            pic = card_picture(k);
            VCALL(dst, 0x18, pic, x - card[0] / 2, y - card[1] / 2, fade, 0, card, 0);
        }
        return;
    }
    t -= 0x40;
    if (t < 0x48) {
        if (t == 0) SOUND(0x1000001a);
        DRAW_PART(dst, shot, 0, 0, 0, 0);
        int alpha = clamp255(t * 4 - 0x20), at = Draw_SPOT(4);
        measure(list, 4, &w, &h);
        pic = picture_at(list, 4);
        int low = (0xff - alpha) / 4 + at % 1000;
        DRAW_FADED(dst, pic, 400 - w / 2 - at / 1000, low - h / 2, alpha, 0, 0);
        pic = picture_at(list, 5);
        DRAW_FADED(dst, pic, at / 1000 - w / 2 + 400, low - h / 2, alpha, 0, 0);

        alpha = clamp255(t * 4);
        at = Draw_SPOT(3);
        measure(list, 3, &w, &h);
        pic = picture_at(list, 3);
        DRAW_FADED(dst, pic, at / 1000 - w / 2 + 400, (0xff - alpha) / 4 + at % 1000 - h / 2, alpha, 0, 0);

        alpha = clamp255(t * 4 - 0x20);
        int scale = (t - ((t / 8) % 2 == 0 ? 0x10 : 0)) * 2 + 0x70;
        at = Draw_SPOT(2);
        measure(list, 2, &w, &h);
        int size[2] = { scale * w / 256, scale * h / 256 };
        pic = picture_at(list, 2);
        DRAW_FADED(dst, pic, at / 1000 - size[0] / 2 + 400, (0xff - alpha) / 4 - size[1] / 2 + at % 1000, alpha, 0, size);
        return;
    }
    t -= 0x48;
    if (t < 0xc0) {
        int blink = (t / 8) % 2;
        if (t == 0) {
            DRAW_PART(back, shot, 0, 0, 0, 0);
            draw_set(self, back, blink, &w, &h);
            for (int k = 0; k < 3; k++) VCALL(list, ASSETLIST_UNLOAD, k + 3);
        }
        DRAW_PART(dst, back, 0, 0, 0, 0);
        if (blink) draw_set(self, dst, blink, &w, &h);
        int scale = (8 - (blink == 0)) << 5, at = Draw_SPOT(2);
        measure(list, 2, &w, &h);
        int size[2] = { scale * w / 256, scale * h / 256 };
        pic = picture_at(list, 2);
        PUT(dst, pic, at / 1000 - size[0] / 2 + 400, at % 1000 - size[1] / 2, 0, size, 0);
        return;
    }
    t -= 0xc0;
    if (t < 0xc0) {
        if (t == 0) {
            SOUND(0x1000001b);
            for (int k = 0; k < 3; k++) VCALL(list, ASSETLIST_UNLOAD, k + 6);
            DRAW_PART(back, shot, 0, 0, 0, 0);
            draw_set(self, back, 2, &w, &h);
            int at = Draw_SPOT(2);
            measure(list, 2, &w, &h);
            int size[2] = { (w << 8) / 256, (h << 8) / 256 };
            pic = picture_at(list, 2);
            PUT(back, pic, at / 1000 - size[0] / 2 + 400, at % 1000 - size[1] / 2, 0, size, 0);
        }
        /* the middle picture grows with a square hole in it, drawn as the four pieces around the hole */
        int scale = (t + 8) << 5, at = Draw_SPOT(2);
        measure(list, 2, &w, &h);
        int cx = at / 1000 + 400, cy = at % 1000;
        int half = (scale * 3 - 0x300) * 20 / 256 / 2;
        int size[2] = { scale * w / 256, scale * h / 256 };
        int top = cy - half, bottom = cy + half;
        struct rect clip = { 0, 0, 800, top < 0 ? 0 : top };
        pic = picture_at(list, 2);
        PUT(back, pic, cx - size[0] / 2, cy - size[1] / 2, 0, size, &clip);
        clip = (struct rect){ 0, bottom > 600 ? 600 : bottom, 800, 600 };
        pic = picture_at(list, 2);
        PUT(back, pic, cx - size[0] / 2, cy - size[1] / 2, 0, size, &clip);
        if (top < 0) top = 0;
        if (bottom > 600) bottom = 600;
        clip = (struct rect){ 0, top, cx - half < 0 ? 0 : cx - half, bottom };
        pic = picture_at(list, 2);
        PUT(back, pic, cx - size[0] / 2, cy - size[1] / 2, 0, size, &clip);
        clip = (struct rect){ cx + half > 800 ? 800 : cx + half, top, 800, bottom };
        pic = picture_at(list, 2);
        PUT(back, pic, cx - size[0] / 2, cy - size[1] / 2, 0, size, &clip);
        DRAW_PART(dst, back, 0, 0, 0, 0);
        return;
    }
    t -= 0xc0;
    if (t < 0x20) {
        CALL(Transition_DrawWipe, dst, back, shot, 0, 0, (0x20 - t) << 3);
        return;
    }
    self->unknown_14 = 0;
    DRAW_PART(dst, shot, 0, 0, 0, 0);
    self->active = t - 0x20 < 5;
}
