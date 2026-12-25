#include "../types/asset_list.h"
#include "../cards.h"
#include "../types/image_list.h"
#include "../pictures.h"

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
#define SPOT(n) (((AssetEntry *)self->pictures.list.names)[n].priority)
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
    int at = SPOT(set * 3 + 4);
    uint32_t pic;
    measure(list, set * 3 + 4, w, h);
    pic = picture_at(list, set * 3 + 4);
    PUT(dst, pic, 400 - *w / 2 - at / 1000, at % 1000 - *h / 2, 0, 0, 0);
    pic = picture_at(list, set * 3 + 5);
    PUT(dst, pic, at / 1000 - *w / 2 + 400, at % 1000 - *h / 2, 0, 0, 0);
    at = SPOT(set * 3 + 3);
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
        int burn = t * 2, at = SPOT(0);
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
        int alpha = clamp255(t * 4 - 0x20), at = SPOT(4);
        measure(list, 4, &w, &h);
        pic = picture_at(list, 4);
        int low = (0xff - alpha) / 4 + at % 1000;
        DRAW_FADED(dst, pic, 400 - w / 2 - at / 1000, low - h / 2, alpha, 0, 0);
        pic = picture_at(list, 5);
        DRAW_FADED(dst, pic, at / 1000 - w / 2 + 400, low - h / 2, alpha, 0, 0);

        alpha = clamp255(t * 4);
        at = SPOT(3);
        measure(list, 3, &w, &h);
        pic = picture_at(list, 3);
        DRAW_FADED(dst, pic, at / 1000 - w / 2 + 400, (0xff - alpha) / 4 + at % 1000 - h / 2, alpha, 0, 0);

        alpha = clamp255(t * 4 - 0x20);
        int scale = (t - ((t / 8) % 2 == 0 ? 0x10 : 0)) * 2 + 0x70;
        at = SPOT(2);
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
        int scale = (8 - (blink == 0)) << 5, at = SPOT(2);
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
            int at = SPOT(2);
            measure(list, 2, &w, &h);
            int size[2] = { (w << 8) / 256, (h << 8) / 256 };
            pic = picture_at(list, 2);
            PUT(back, pic, at / 1000 - size[0] / 2 + 400, at % 1000 - size[1] / 2, 0, size, 0);
        }
        /* the middle picture grows with a square hole in it, drawn as the four pieces around the hole */
        int scale = (t + 8) << 5, at = SPOT(2);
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
