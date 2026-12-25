/* Screen wipes and circle transition */
#include "../pictures.h"
#include "../types/surface.h"
#include "../types/transition.h"

/* Draws a 3-part wipe: one plain draw of the next screen once progress reaches 0x100, otherwise the
 * current screen above and below a growing centre band of the next one, plus a 32-step edge strip. */
GAME_FN(0x4246f0, CDECLCALL, uint32_t, Transition_DrawWipe,
        (Surface *dst, Surface *next, Surface *current, int32_t x, int32_t y, int32_t progress)) {
    /* one array holds both source rects: rect[1..4] for the band draws, rect[5..8] for the edge strip */
    int32_t rect[9];
    int32_t start = progress;
    int32_t height, half, product, shift, top, bottom, i;

    if (progress < 0)
        return 0;
    if (progress >= 0x100)
        return VCALL(dst, SURFACE_DRAW, next, x, y, 0, 0, 0);

    /* SURFACE_GET_SIZE writes the surface width over rect[0] and the height over progress */
    VCALL(current, SURFACE_GET_SIZE, &rect[0], &progress);
    height = progress;
    half = height / 2;
    rect[2] = 0;
    rect[1] = 0;
    product = (int32_t)((uint32_t)half * (uint32_t)start);
    shift = (int32_t)((uint32_t)product + (uint32_t)((product >> 31) & 0xff)) >> 8;
    rect[3] = rect[0];
    rect[4] = half - shift;

    VCALL(dst, SURFACE_DRAW, current, x, y, &rect[1], 0, 0);

    {
        int32_t band_top = rect[4];
        rect[2] = band_top;
        rect[4] = height / 2 + shift;
        VCALL(dst, SURFACE_DRAW, next, x, band_top + y, &rect[1], 0, 0);
    }

    {
        int32_t band_bottom = rect[4];
        rect[2] = band_bottom;
        rect[4] = height;
        VCALL(dst, SURFACE_DRAW, current, x, band_bottom + y, &rect[1], 0, 0);
    }

    rect[5] = rect[1];
    rect[6] = rect[2];
    rect[7] = rect[3];
    rect[8] = rect[4];

    half = height / 2;
    top = half - shift - 0x20;
    bottom = half + shift + 0x20;

    for (i = 0; i < 0x20; i++) {
        if (i != 0) {
            top = rect[4];
            bottom = rect[6];
        }
        rect[8] = bottom;
        rect[6] = bottom - 1;
        rect[2] = top;
        rect[4] = top + 1;
        CALL_THIS(((uint32_t *)*(uint32_t *)dst)[6], dst, next, x, (uint32_t)(top + y),
                  (uint32_t)(i * 8), (uint32_t)(uintptr_t)&rect[1], 0, 0);
        CALL_THIS(((uint32_t *)*(uint32_t *)dst)[6], dst, next, x, (uint32_t)(rect[6] + y),
                  (uint32_t)(i * 8), (uint32_t)(uintptr_t)&rect[5], 0, 0);
    }
    return 0;
}

/* Makes sure the transition's two 800x600 work surfaces exist, then draws or clears the screen
 * depending on the fade level and the mode flag. */
GAME_FN(0x4248a0, CDECLCALL, uint32_t, Transition_DrawProgress,
        (Surface *screen, Transition *trans, Surface *picture, int32_t level, uint32_t flags))
{
    uint32_t rect[4];
    uint32_t mode = flags & 0xff;
    Surface *front;
    Surface *back;

    if (trans->pictures[1].obj == NULL) {
        SharedRef *ref = &trans->pictures[1];
        uint32_t made = CALL(Surface_MakeNew);
        CALL_THIS(FIELD(uint32_t, ref->vtbl, 4), ref);
        if (made != 0) {
            ref->obj = (void *)(uintptr_t)made;
            ref->prev = ref;
            ref->next = ref;
        }
        VCALL(trans->pictures[1].obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
        ((Surface *)trans->pictures[1].obj)->keep_pixels = 1;
    }
    front = (Surface *)trans->pictures[1].obj;

    if (trans->pictures[2].obj == NULL) {
        SharedRef *ref = &trans->pictures[2];
        uint32_t made = CALL(Surface_MakeNew);
        CALL_THIS(FIELD(uint32_t, ref->vtbl, 4), ref);
        if (made != 0) {
            ref->obj = (void *)(uintptr_t)made;
            ref->prev = ref;
            ref->next = ref;
        }
        VCALL(trans->pictures[2].obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
        ((Surface *)trans->pictures[2].obj)->keep_pixels = 1;
    }
    back = (Surface *)trans->pictures[2].obj;

    if (level <= 0) {
        if (mode != 0)
            VCALL(front, SURFACE_FILL_RECT, 0);
        return VCALL(screen, SURFACE_FILL_RECT, 0);
    }
    if (level >= 0x100) {
        if (mode != 0)
            VCALL(front, SURFACE_DRAW, picture, 0, 0, 0, 0, 0);
        return VCALL(screen, SURFACE_DRAW, picture, 0, 0, 0, 0, 0);
    }
    if (mode == 0) {
        rect[0] = 0;
        rect[1] = 0;
        rect[2] = 800;
        rect[3] = 300;
        VCALL(back, SURFACE_DRAW, picture, 0, 0, 0, 0, 0);
        CALL(Surface_FadeRect, back, level, rect);
    } else {
        rect[0] = 0;
        rect[1] = 300;
        rect[2] = 800;
        rect[3] = 600;
        CALL(Surface_FadeRect, back, level, rect);
        VCALL(front, SURFACE_DRAW, back, 0, 0, 0, 0, 0);
    }
    return VCALL(screen, SURFACE_DRAW, front, 0, 0, 0, 0, 0);
}

/* src shows inside a circle that grows from the center toward a point. */
GAME_FN(0x424a30, CDECLCALL, uint32_t, Transition_DrawCircle, (uint32_t dst, uint32_t src, int x, int y, int size, int t))
{
    int across = ((size - 500) * t * 2 + 256000) / 256;
    int cx = ((x - 400) * t + 102400) / 256;
    int cy = ((y - 300) * t + 76800) / 256;
    int square = across * across / 4;

    for (int row = cy - across / 2; row <= cy; row++) {
        int32_t clip[4];
        int w = (int)(int64_t)(2 * sqrtl(square - (row - cy) * (row - cy)));
        int left = cx - w / 2;

        WIN32(SetRect, clip, left, row, left + w, row + 1);
        VCALL(dst, 0xc, src, 0, 0, 0, 0, clip);
        WIN32(SetRect, clip, left, 2 * cy - row, left + w, 2 * cy - row + 1);
        VCALL(dst, 0xc, src, 0, 0, 0, 0, clip);
    }
    return 0;
}

typedef struct Rect4 {
    uint32_t left;   /* 0x00 */
    uint32_t top;    /* 0x04 */
    uint32_t right;  /* 0x08 */
    uint32_t bottom; /* 0x0c */
} Rect4;
_Static_assert(offsetof(Rect4, left) == 0 && offsetof(Rect4, top) == 4 &&
               offsetof(Rect4, right) == 8 && offsetof(Rect4, bottom) == 0xc, "Rect4");

/* divide by 256 toward zero, the way the original's integer math does it */
static uint32_t Div256Trunc(uint32_t x)
{
    if (x & 0x80000000u) x += 0xffu;
    return (x >> 8) | ((x & 0x80000000u) ? 0xff000000u : 0u);
}

/* divide by 2 toward zero */
static uint32_t Div2Trunc(uint32_t x)
{
    if (x & 0x80000000u) x += 1u;
    return (x >> 1) | ((x & 0x80000000u) ? 0x80000000u : 0u);
}

/* Draws a rectangle scaled around the screen center. */
GAME_FN(0x424bc0, CDECLCALL, uint32_t, Transition_DrawScaled,
        (uint32_t *self, uint32_t src, int32_t x, int32_t y, int32_t w, int32_t h, int32_t t))
{
    uint32_t center_x = ((uint32_t)x - 400u) * (uint32_t)t + 0x19000u;
    uint32_t center_y = ((uint32_t)y - 300u) * (uint32_t)t + 0x12c00u;
    uint32_t scaled_w = ((uint32_t)w - 400u) * (uint32_t)t;
    uint32_t scaled_h = ((uint32_t)h - 300u) * (uint32_t)t;

    uint32_t mid_x = Div256Trunc(center_x);
    uint32_t mid_y = Div256Trunc(center_y);
    uint32_t half_w = Div2Trunc(Div256Trunc(scaled_w + scaled_w + 0x32000u));
    uint32_t half_h = Div2Trunc(Div256Trunc(scaled_h + scaled_h + 0x25800u));

    Rect4 rect;
    rect.left = mid_x - half_w;
    rect.top = mid_y - half_h;
    rect.right = mid_x + half_w;
    rect.bottom = mid_y + half_h;

    uint32_t vtable = *self;
    CALL_THIS(((uint32_t *)vtable)[3], self, src, 0, 0, 0, 0, &rect);
    return 0;
}

GAME_EMPTY_INIT(0x55d420, Transition_StaticInit1)

/* constructor: builds 4 sub-objects at +4, a member at +0x48, sets vtables and clears fields */
GAME_FN(0x55d450, THISCALL, uint32_t, Transition_Construct, (Transition *self)) {
    CALL(Array_ConstructEach, &self->pictures[0], 0x10, 4, AT_SurfaceRef_ConstructEmpty, AT_SharedRef_DestructLayer);
    CALL(Slide_Construct, &self->progress);
    self->scenes.obj = 0;
    self->scenes.vtbl = ADDR(SceneStackRef_Vtable);
    self->scenes.prev = 0;
    self->scenes.next = 0;
    self->vtbl = ADDR(Transition_Vtable);
    self->active = 0;
    self->unknown_45 = 0;
    self->unknown_80 = 0;
    CALL(Slide_SetRange, &self->progress, 0, 0x100, 0x10);
    return (uint32_t)self;
}

/* initializes a ListNode with a null object and no shared reference */
GAME_FN(0x55d4e0, THISCALL, uint32_t, SurfaceRef_ConstructEmpty, (SharedRef *self)) {
    return CALL(SharedRef_ConstructLayer, self, 0, 0);
}

/* sets two flags and a field, then forwards the remaining args to two helpers on the sub-object at +0x48 */
GAME_FN(0x55d4f0, THISCALL, uint32_t, Transition_Start, (Transition *self, uint32_t kind, uint32_t step, uint32_t from, uint32_t to)) {
    self->active = 1;
    self->unknown_45 = 1;
    self->kind = kind;
    CALL(Slide_SetRange, &self->progress, from, to, step);
    return CALL(Slide_Reset, &self->progress);
}
