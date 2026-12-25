/* Screen between the duels of a match */
#include "../types/asset_list.h"
#include "../types/duel.h"
#include "../types/game_mouse.h"
#include "../types/keys.h"
#include "../types/match.h"
#include "../pictures.h"

GAME_EMPTY_INIT(0x444460, Match_StaticInit)

/* the parts of the panel that shows how the last duel ended; picture() knows the fields of the picture list */
struct ResultPanel {
    uint8_t pad0[4];
    uint8_t shown;              /* 0x04  cleared once the animation is over */
    uint8_t pad5[0xb];
    uint32_t fade;              /* 0x10  how far the fade has gone */
    uint8_t running;            /* 0x14  the fade timer is in use */
    uint8_t pad15[3];
    uint8_t pictures[1];        /* 0x18 */
};
_Static_assert(offsetof(struct ResultPanel, shown) == 0x4 && offsetof(struct ResultPanel, fade) == 0x10
    && offsetof(struct ResultPanel, running) == 0x14 && offsetof(struct ResultPanel, pictures) == 0x18,
    "ResultPanel");

/* Animates the last result while its fade timer runs; the picture depends on how the last duel ended. */
GAME_FN(0x444490, THISCALL, uint32_t, Match_DrawLastResult, (struct ResultPanel *self, void *arg)) {
    if (self->running != 0) {
        self->fade += 16;
    }

    int32_t result = (int32_t)GAME_VAR(uint8_t, 0x5f3257 + (uint32_t)Match_DuelCount) - 1;
    uint32_t lost = CALL(Net_IsLost);
    if (lost != 0) {
        result = RESULT_DRAW;
    }

    uint32_t fade = 256 - self->fade;
    if ((int32_t)fade <= 0 || result < 0) {
        self->shown = 0;
        return lost;
    }

    uint32_t slot = (uint32_t)result;
    uint32_t entry = picture(self->pictures, &slot);
    return VCALL(arg, 0x50, entry, 400, 300, 0, fade);
}

/* the marks list a match screen keeps inside itself: which spots are taken and the entry drawn in each */
typedef struct Marks {
    uint32_t vtable;        /* 0x00 */
    uint8_t rest[0x24];     /* 0x04 */
    uint32_t *slots;        /* 0x28 */
    uint8_t tail[0x34];     /* 0x2c */
    uint32_t *entries;      /* 0x60  one 8-byte record per spot, the drawn object at +4 */
} Marks;

/* the display settings the match points at, only the alignment mode is used here */
typedef struct DisplaySettings {
    uint8_t pad[4];         /* 0x00 */
    uint32_t mode;          /* 0x04 */
} DisplaySettings;

/* Draws a mark: looks its spot up in the marks twice, frees the slot, aligns the position by the entry's
 * size as the display mode asks and calls a draw method on the first argument. */
GAME_FN(0x444540, THISCALL, uint32_t, Match_DrawMark,
        (uint8_t *self, uint32_t drawer, uint32_t spot_number, uint32_t x, uint32_t y, uint32_t extra))
{
    Marks *marks = (Marks *)(self + 0x1c);
    int32_t width = ORIG_STACK(int32_t, 0x10);
    int32_t height = ORIG_STACK(int32_t, 0x14);
    uint32_t draw_x, draw_y;
    uint32_t spot = spot_number;

    uint32_t *finder = FIELD(uint32_t *, self, 0x6c);
    VCALL(finder, 0, &spot);

    VCALL(marks, 0x8, spot, 0xffffffff);
    marks->slots[spot] = 0;

    void *entry = (void *)marks->entries[spot * 2 + 1];
    VCALL(entry, 0x38, &width, &height);

    uint32_t mode = FIELD(DisplaySettings *, self, 0x24)->mode;
    draw_x = x;
    draw_y = y;
    switch (mode) {
    case 0:
        draw_x = x - (uint32_t)(width >> 1);
        draw_y = y - (uint32_t)(height >> 1);
        break;
    case 2:
        draw_x = x - (uint32_t)width;
        break;
    case 3:
        draw_y = y - (uint32_t)height;
        break;
    case 4:
        draw_x = x - (uint32_t)width;
        draw_y = y - (uint32_t)height;
        break;
    }

    uint32_t spot2 = spot_number;
    uint32_t *finder2 = FIELD(uint32_t *, self, 0x6c);
    VCALL(finder2, 0, &spot2);
    uint32_t index = spot2;

    VCALL(marks, 0x8, index, 0xffffffff);
    marks->slots[index] = 0;

    void *entry2 = (void *)marks->entries[index * 2 + 1];
    uint32_t drawer_vtable = FIELD(uint32_t, drawer, 0);

    if (extra != 0)
        return CALL_THIS(FIELD(uint32_t, drawer_vtable, 0xb0), drawer, entry2, draw_x, draw_y, extra, 0, 0, 0);
    return CALL_THIS(FIELD(uint32_t, drawer_vtable, 0x4c), drawer, entry2, draw_x, draw_y, 0, 0, 0);
}

/* draws the win/draw marks of the finished duels of a match, according to Match_DuelResults */
typedef struct Inner4446d0 Inner4446d0;

struct Inner4446d0 {
    uint8_t pad00[0x0c];
    int32_t x_base;     /* 0x0c */
    uint32_t pad10;     /* 0x10 */
    int32_t y_base;     /* 0x14 */
    uint32_t pad18;     /* 0x18 */
    int32_t step;       /* 0x1c */
    uint32_t pad20[3];  /* 0x20 */
    int32_t step2;      /* 0x2c */
};
_Static_assert(offsetof(Inner4446d0, x_base) == 0x0c &&
               offsetof(Inner4446d0, y_base) == 0x14 &&
               offsetof(Inner4446d0, step) == 0x1c &&
               offsetof(Inner4446d0, step2) == 0x2c, "Inner4446d0");

typedef struct Outer4446d0 Outer4446d0;

struct Outer4446d0 {
    uint32_t pad00[9];  /* 0x00 */
    Inner4446d0 *inner; /* 0x24 */
};
_Static_assert(offsetof(Outer4446d0, inner) == 0x24, "Outer4446d0");

GAME_FN(0x4446d0, THISCALL, uint32_t, Match_DrawResultMarks,
        (Outer4446d0 *self, uint32_t draw, uint32_t result, uint32_t base_x, uint32_t base_y, uint32_t extra))
{
    Inner4446d0 *in = self->inner;

    uint8_t kind = *(const uint8_t *)(ADDR(Match_DuelResults) + result);

    uint32_t x_off = (uint32_t)in->x_base;
    uint32_t y_off = (uint32_t)in->y_base;

    int32_t step = in->step;
    int32_t step2 = in->step2;
    int32_t step_y = step / 1000;
    int32_t step_x = step % 1000;
    int32_t step2_y = step2 % 1000;
    int32_t step2_x = -(step2 / 1000);

    uint32_t step_x_all = (uint32_t)step_x * result;
    uint32_t step_y_all = (uint32_t)step_y * result;

    if (kind == 1 || kind == 2) {
        uint32_t x = x_off + step_x_all + base_x;
        uint32_t y = y_off + step_y_all + base_y;

        CALL(Match_DrawMark, self, draw, (kind == 1) ? 4u : 2u, x, y, extra);

        x = step_x_all + (uint32_t)step2_x + x_off + base_x;
        y = step_y_all + (uint32_t)step2_y + y_off + base_y;

        return CALL(Match_DrawMark, self, draw, (kind == 1) ? 1u : 3u, x, y, extra);
    }

    if (kind == 3) {
        uint32_t x = (uint32_t)(step2_x / 2) + x_off + step_x_all + base_x;
        uint32_t y = (uint32_t)(step2_y / 2) + y_off + step_y_all + base_y;

        return CALL(Match_DrawMark, self, draw, 5u, x, y, extra);
    }

    return (uint32_t)kind - 3u;
}

/* C does not define right shifts of negative numbers, so spell out the arithmetic shift. */
static int32_t Sar32(int32_t value, unsigned shift) {
    uint32_t bits = (uint32_t)value;
    if (value < 0) {
        return (int32_t)~((~bits) >> shift);
    }
    return (int32_t)(bits >> shift);
}

/* half of a size, rounded towards zero */
static int32_t half(int32_t value) {
    return (int32_t)((uint32_t)value + (value < 0)) >> 1;
}

/* a 24.8 number without its fraction, rounded towards zero */
static int32_t whole(int32_t value) {
    return Sar32((int32_t)((uint32_t)value + (value < 0 ? 255u : 0u)), 8);
}

/* Draws the match board and its result display. */
GAME_FN(0x444870, THISCALL, void, Match_DrawBoard,
        (MatchBanner *self, void *target, int32_t progress, int32_t alpha)) {
    int32_t height = (int32_t)ORIG_STACK(uint32_t, 0x14);
    int32_t width = (int32_t)ORIG_STACK(uint32_t, 0x1c);
    int32_t center_x = 400;
    int32_t center_y = 300;
    int32_t y_shift = 0;

    uint32_t first = CALL(ImageList_Get, &self->pictures, 0);
    PICTURE_SIZE(first, &width, &height);

    if (progress == 0) {
        y_shift = Sar32((int32_t)(0u - (256u - (uint32_t)alpha) * (uint32_t)height << 1), 8);
    } else if (progress > 0x80) {
        y_shift = progress - 0x80;
    } else if (progress >= 0x40) {
        /* shakes by up to 8 pixels either way */
        center_x = CALL(Random_Next, ADDR(Rand_Twister)) % 17u + 392;
        center_y = CALL(Random_Next, ADDR(Rand_Twister)) % 17u + 292;
    }

    /* the list gives each picture a place as x * 1000 + y */
    int32_t left_spot = FIELD(int32_t, self->pictures.list.names, 0x4c);
    int32_t left_index = 9;
    uint32_t left = picture(&self->pictures, &left_index);

    int32_t half_shift = half(y_shift);

    int32_t left_y = -half(height);
    left_y -= (left_spot % 1000);
    left_y += half_shift;
    left_y += center_y;

    int32_t left_x = (left_spot / 1000) - half(width);
    left_x += center_x;

    DRAW_FADED(target, left, left_x, left_y, alpha, 0, 0);

    int32_t right_spot = FIELD(int32_t, self->pictures.list.names, 0x54);
    int32_t right_index = 10;
    uint32_t right = picture(&self->pictures, &right_index);

    int32_t right_y = -half(height);
    right_y -= (right_spot % 1000);
    right_y += half_shift;
    right_y += center_y;

    int32_t right_x = (right_spot / 1000) - half(width);
    right_x += center_x;

    DRAW_FADED(target, right, right_x, right_y, alpha, 0, 0);

    int32_t board_index = 0;
    uint32_t board = picture(&self->pictures, &board_index);

    int32_t board_y = center_y + half_shift;
    VCALL(target, SURFACE_DRAW_ALIGNED, board, center_x, board_y, 0, alpha);

    if (progress == 0)
        return;

    uint32_t result = Match_Result;
    uint32_t result_index = result + 5u;

    int32_t measured_index = result_index;
    uint32_t plate = picture(&self->pictures, &measured_index);

    int32_t plate_width = (int32_t)ORIG_STACK(uint32_t, 0x28);
    int32_t plate_height = (int32_t)ORIG_STACK(uint32_t, 0x2c);
    PICTURE_SIZE(plate, &plate_width, &plate_height);

    /* the result comes in larger and settles at full size */
    uint32_t factor;
    if (progress < 0x40) {
        uint32_t angle = (((uint32_t)progress << 1) - 0x80u) & 0x1ffu;
        int32_t cosine = *(int32_t *)(ADDR(Math_Cosines) + angle * 4u);
        factor = 0x180u - (uint32_t)Sar32(cosine, 9);
    } else {
        factor = 0x100u;
    }

    uint32_t drawn_index = result_index;
    int32_t scaled[2] = { whole((int32_t)(factor * (uint32_t)plate_width)),
                          whole((int32_t)(factor * (uint32_t)plate_height)) };

    uint32_t result_picture = picture(&self->pictures, (int32_t *)&drawn_index);

    int32_t final_y = 300 - half(scaled[1]);
    final_y -= y_shift;
    int32_t final_x = 400 - half(scaled[0]);

    DRAW_FADED(target, result_picture, final_x, final_y, alpha, 0, scaled);
}

static Surface *take_picture(MatchBanner *self, int32_t *slot) {
    uint32_t *numbers = (uint32_t *)self->pictures.list.ref.obj;
    uint32_t *numbers_vtbl = (uint32_t *)*numbers;
    *slot = 0;
    CALL_THIS(numbers_vtbl[0], numbers, slot);
    int32_t index = *slot;
    VCALL(&self->pictures, ASSETLIST_USE, index, 0xffffffffu);
    FIELD(uint32_t *, &self->pictures, 0x28)[index] = 0;
    return (Surface *)((OwnedPtr *)self->pictures.list.images.first)[index].ptr;
}

/* while the banner is at rest, marks its first picture to keep its pixels and draws the results onto it */
GAME_FN(0x444c10, THISCALL, void, Match_UpdateBanner, (MatchBanner *self)) {
    int32_t *slot = (int32_t *)((uint8_t *)guest_frame() + 0x10);

    if (self->stage != 0 || self->frame != 0)
        return;

    take_picture(self, slot)->keep_pixels = 1;

    int32_t count = Match_DuelCount;
    for (int32_t i = 0; i < count; i++) {
        Surface *board = take_picture(self, slot);
        CALL(Match_DrawResultMarks, self, board, i, 0, 0, 0);
    }
}

/* one step of a fade: a sine table entry down to 0..0x100, with the sign kept */
static uint32_t FadeByte(uint32_t word) {
    uint32_t out = word >> 8;
    if (word & 0x80000000u) out |= 0xff000000u;
    return out;
}

static void NextStage(MatchBanner *self) {
    uint32_t stage = self->stage;
    self->frame = 0;
    self->stage = stage + 1u;
}

/* the second mouse button or the confirm key went down */
static int SkipPressed(void) {
    GameMouse *mouse = Mouse_Object;
    uint32_t pressed = VCALL(mouse, MOUSE_IS_PRESSED2);
    if ((pressed & 0xffu) != 0) return 1;

    pressed = CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM);
    return (pressed & 0xffu) != 0;
}

/* shows the board between duels: fades in, flashes the result, scrolls, waits for a press and fades out */
GAME_FN(0x444cd0, THISCALL, void, Match_DrawBanner, (MatchBanner *self, uint32_t dst)) {
    uint32_t stage = self->stage;
    if (stage > 5u) return;

    switch (stage) {
    case 0: {
        uint32_t frame = self->frame;
        uint32_t shade = FadeByte(Math_Cosines[(frame * 4u - 0x80u) & 0x1ffu]);

        CALL(Match_DrawBoard, self, dst, 0u, shade);

        uint32_t next = self->frame + 1u;
        self->frame = next;
        if (next == 0x20u) NextStage(self);
        return;
    }

    case 1: {
        uint32_t target = dst;

        CALL(Match_DrawBoard, self, target, 0u, 0x100u);

        uint32_t frame = self->frame;
        if ((int32_t)frame < 0x20 && (frame & 4u) == 0u) {
            uint32_t picture = CALL(ImageList_Get, &self->pictures, 0u);
            uint32_t table = *(uint32_t *)picture;
            uint32_t height = (uint32_t)self;

            CALL_THIS(FIELD(uint32_t, table, SURFACE_GET_SIZE), picture, &dst, &height);   /* dst's slot gets the width */

            uint32_t x = 0x190u - (uint32_t)((int32_t)dst / 2);
            uint32_t y = 0x12cu - (uint32_t)((int32_t)height / 2);
            uint32_t duel = (uint32_t)Match_DuelCount - 1u;

            CALL(Match_DrawResultMarks, self, target, duel, x, y, 0x40u);
        }

        uint32_t next = self->frame + 1u;
        self->frame = next;
        if ((int32_t)next < 0x20) return;

        if (Match_Result != 0u) {
            NextStage(self);
            return;
        }
        if (SkipPressed()) {
            self->running = 0;
        }
        return;
    }

    case 2: {
        uint32_t frame = self->frame;

        CALL(Match_DrawBoard, self, dst, frame << 3, 0x100);

        uint32_t old = self->frame;
        self->frame = old + 1u;
        if (old == 0x20u) NextStage(self);
        return;
    }

    case 3:
        CALL(Match_DrawBoard, self, dst, 0x100, 0x100);

        if (!SkipPressed()) return;
        if (Match_Result == 1u) {
            NextStage(self);
            return;
        }
        self->running = 0;
        return;

    case 4: {
        uint32_t frame = self->frame;
        uint32_t shade = FadeByte(Math_Cosines[(frame << 2) & 0x1ffu]);

        CALL(Match_DrawBoard, self, dst, 0x100, shade);

        uint32_t next = self->frame + 1u;
        self->frame = next;
        if (next == 0x20u) NextStage(self);
        return;
    }

    case 5:
        self->running = 0;
        return;

    default:
        return;
    }
}

/* byte getter at offset 0x18 */
GAME_FN(0x4489b0, THISCALL, uint8_t, Match_IsScreenActive, (uint8_t *self)) {
    return FIELD(uint8_t, self, 0x18);
}

GAME_DELETE(0x4489c0, Match_DeleteBanner, Match_DestructBanner)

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

GAME_FN(0x4489e0, THISCALL, uint32_t, Match_DestructBanner, (MatchBanner *self)) {
    Layout_Destruct(&self->pictures);
    return CALL(ScreenObject_Destruct, self);
}
