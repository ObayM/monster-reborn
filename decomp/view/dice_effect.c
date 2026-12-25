/* Dice roll */
#include "../types/asset_list.h"
#include "../types/image_list.h"
#include "../pictures.h"
#include "../types/screen_object.h"
#include "../types/surface.h"

/* constructs the dice-effect object, its subobjects, path strings, and state fields */
static void Call64Store(volatile uint32_t *dst, uint32_t a, uint32_t b, uint32_t c) {
    unsigned long long r = CALL64(Place_GetScreenPos, a, b, c);
    dst[0] = (uint32_t)r;
    dst[1] = (uint32_t)(r >> 32);
}

GAME_FN(0x4568c0, THISCALL, uint32_t, DiceEffect_Construct, (uint8_t *self, uint16_t *arg1, uint32_t arg2)) {
    uint8_t alloc1 = ORIG_STACK(uint8_t, 0x12);
    uint8_t alloc2 = ORIG_STACK(uint8_t, 0x13);
    Layout *layout = (Layout *)(self + 0x20);
    String path;
    String prefix;
    uint32_t joined[4];   /* the combined path, handed on as the 16 bytes of a string */

    CALL(ScreenObject_Construct, self, 1u);

    CALL(AssetList_Construct, &layout->list);
    layout->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    layout->name.alloc = (uint8_t)(uint32_t)arg1;
    CALL(String_Tidy, &layout->name, 0u);
    layout->list.vtbl = ADDR(Layout_Vtable);

    ((ScreenObject *)self)->vtbl = ADDR(DiceEffect_Vtable);

    uint32_t pathRef = CALL(String_Construct, &path, (const char *)STR(0x5ebe14, "duel/effect/dice.txt"), &alloc1);
    uint32_t prefixRef = CALL(String_Construct, &prefix, (const char *)STR(0x5eb5e0, "Mege/y/"), &alloc2);

    CALL(String_Concat, joined, prefixRef, pathRef);

    CALL_THIS(*(uint32_t *)layout->list.vtbl, layout, joined[0], joined[1], joined[2], joined[3]);

    CALL(String_Tidy, &prefix, 1u);

    uint8_t *text = (uint8_t *)path.text;
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }

    FIELD(uint32_t, self, 0x0c) = 0x110u;
    FIELD(uint32_t, self, 0x10) = 0xffffff00u;

    uint16_t select = *arg1;
    uint32_t player = select & 1u;
    uint32_t place = (select >> 1) & 0x1fu;
    uint32_t card = (select >> 6) & 0xffu;
    Call64Store((volatile uint32_t *)(self + 0x18), player, place, card);
    FIELD(uint32_t, self, 0x14) = arg2;

    return (uint32_t)self;
}

GAME_DELETE(0x456a30, DiceEffect_Delete, DiceEffect_Destruct)

/* lets go of a layout's name and pictures */
static void free_layout(Layout *layout)
{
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
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
    CALL(AssetList_Destruct, &layout->list);
}

/* releases the dice pictures, then the base object */
GAME_FN(0x456a50, THISCALL, uint32_t, DiceEffect_Destruct, (uint8_t *self)) {
    free_layout((Layout *)(self + 0x20));
    return CALL(ScreenObject_Destruct, self);
}

/* the counter climbs by 8 each step; the flag says whether it is still below 0x300 */
typedef struct Counter Counter;

struct Counter {
    uint8_t pad0[4];   /* 0x00 */
    uint8_t flag;      /* 0x04 */
    uint8_t pad1[11];  /* 0x05 */
    int32_t count;     /* 0x10 */
};
_Static_assert(offsetof(Counter, flag) == 4 && offsetof(Counter, count) == 0x10, "Counter");

GAME_FN(0x456b70, THISCALL, void, DiceEffect_Update, (Counter *self)) {
    self->count += 8;
    self->flag = self->count < 0x300;
}

/* a thrown die */
typedef struct DiceEffect {
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint8_t unknown_05[0x0b];
    int32_t time;               /* 0x10 */
    int32_t result;             /* 0x14 */
    int32_t x;                  /* 0x18 */
    int32_t y;                  /* 0x1c */
    Layout pictures;            /* 0x20  each sheet's second number is its count of cells */
} DiceEffect;
_Static_assert(offsetof(DiceEffect, pictures) == 0x20, "DiceEffect");

static int32_t Mul32(int32_t a, int32_t b) {
    return (int32_t)((uint32_t)a * (uint32_t)b);
}

/* gcc only gives the original code with the effect read and written by address */
static uint32_t Load32(uint32_t addr) {
    return *(uint32_t *)addr;
}

static void Store32(uint32_t addr, uint32_t value) {
    *(uint32_t *)addr = value;
}

#define AT(member) (self_addr + offsetof(DiceEffect, member))

typedef struct DiceFrame {
    uint8_t unknown_00[0x10];
    int32_t bounce;             /* 0x10 */
    int32_t roll;               /* 0x14  the sheet rolled, later the alpha */
    uint32_t number;            /* 0x18 */
    int32_t height;             /* 0x1c  of the shadow's sheet */
    int32_t from_bottom;        /* 0x20 */
    int32_t angle;              /* 0x24  later the die's sheet height */
    int32_t word_28;            /* 0x28 */
    int32_t word_2c;            /* 0x2c */
    int32_t size[2];            /* 0x30  width and height drawn at */
    int32_t lean_x;             /* 0x38 */
    int32_t table[14];          /* 0x3c  the two tables by result, with the source rectangle over them */
    Surface *target;            /* 0x74  the argument's slot */
} DiceFrame;
_Static_assert(offsetof(DiceFrame, table) == 0x3c && offsetof(DiceFrame, target) == 0x74, "DiceFrame");

#define LAST_ROLL(result) (frame->table[result])
#define LAST_ANGLE(result) (frame->table[6 + (result)])
#define CELL (frame->table + 1)     /* left, top, right, bottom */

/* has the list load the picture for the number in the slot, then marks it as just used.
 * gcc needs each vtable read before the arguments */
#define LOAD_PICTURE(n, slot, index) \
    void *picker##n = (void *)Load32(AT(pictures.list.ref.obj)); \
    uint32_t pickers##n = *(uint32_t *)picker##n; \
    CALL_THIS(FIELD(uint32_t, pickers##n, 0), picker##n, slot); \
    (index) = *(slot); \
    uint32_t list##n = AT(pictures); \
    uint32_t lists##n = *(uint32_t *)list##n; \
    CALL_THIS(FIELD(uint32_t, lists##n, 8), list##n, index, 0xffffffffu); \
    Store32(Load32(AT(pictures) + 0x28) + index * 4u, 0)
#define PICTURE(index) (((OwnedPtr *)Load32(AT(pictures.list.images.first)))[index].ptr)
#define CELLS(number) (((AssetEntry *)Load32(AT(pictures.list.names)))[number].priority)

/* throws the die with its shadow from below or above to the middle, then fades out the face it shows */
GAME_FN(0x456b90, THISCALL, void, DiceEffect_Draw, (DiceEffect *self, uint32_t dst)) {
    uint32_t self_addr = (uint32_t)self;
    DiceFrame *frame = (DiceFrame *)guest_frame();
    uint32_t index;
    int32_t time;
    int32_t bottom;
    int32_t sine;
    int32_t scale;
    int32_t current;
    int32_t shadow_y;

    (void)dst;

    time = (int32_t)Load32(AT(time));
    bottom = ((int32_t)Load32(AT(y)) < 300) ? 1 : 0;
    frame->from_bottom = bottom;

    sine = 0;
    frame->bounce = 0;

    if (time < 0) {
        frame->bounce = 0;
        sine = 0;
    } else if (time < 0x100) {
        uint32_t at = (((uint32_t)time & 0xffu) - 0x80u) & 0x1ffu;
        sine = Math_Cosines[at] >> 7;
        frame->bounce = sine;
    } else if (time < 0x180) {
        uint32_t at = ((((uint32_t)time * 2u) & 0xffu) - 0x80u) & 0x1ffu;
        sine = Math_Cosines[at] >> 9;
        frame->bounce = sine;
    }

    scale = sine / 2 + 0x100;
    if (time < -0xc0) {
        scale = (int32_t)((uint32_t)Mul32(time, 4) + 0x400u);
    }

    if (time > 0) {
        if (time <= 0x180) {
            int32_t target_x = GAME_VAR(int32_t, 0x5db570);
            int32_t target_y = 0x16c + (bottom ? -128 : 0);
            int32_t step = (0x180 - time) / 8;
            int32_t old_x = (int32_t)Load32(AT(x));
            int32_t old_y = (int32_t)Load32(AT(y));
            int32_t divisor = step + 1;

            frame->size[1] = 300;
            frame->size[0] = target_x;

            Store32(AT(x), Mul32(old_x - target_x, step) / divisor + target_x);
            Store32(AT(y), Mul32(old_y - target_y, step) / divisor + target_y);
        } else if (time <= 0x1c0) {
            int32_t target_x = GAME_VAR(int32_t, 0x5db570);
            Store32(AT(x), target_x);
            if (bottom != 0) {
                Store32(AT(y), time - 0x94);
            } else {
                Store32(AT(y), 0x2ec - time);
            }
        }
    }

    current = (int32_t)Load32(AT(time));

    if (current < 0x1c0) {
        int32_t result;
        int32_t die;
        int32_t base_angle;
        int32_t shadow;
        int32_t cells;
        int32_t crop;
        int32_t crop_angle;
        int32_t cell_width;
        int32_t tilt;
        int32_t tilt_x;
        int32_t drop;
        int32_t fit;
        int32_t x;
        int32_t y;
        int32_t surface;
        uint32_t picture;

        LAST_ROLL(3) = 2;
        LAST_ROLL(4) = 2;
        LAST_ROLL(5) = 2;
        LAST_ANGLE(1) = 8;
        LAST_ANGLE(3) = 8;
        LAST_ROLL(1) = 4;
        LAST_ROLL(2) = 4;
        LAST_ANGLE(0) = 4;
        LAST_ANGLE(2) = 4;
        LAST_ANGLE(4) = 0;
        LAST_ANGLE(5) = 4;
        LAST_ANGLE(6) = 0;

        result = (int32_t)Load32(AT(result));
        die = 0;
        if (current > 0x100) {
            if (result == 0) {
                die = (int32_t)ORIG_STACK(uint32_t, 0x3c);
            } else {
                die = LAST_ROLL(result);
            }
        }
        frame->roll = die;

        base_angle = LAST_ANGLE(result);
        frame->angle = base_angle;

        shadow = die + 1;
        cells = CELLS(shadow);
        frame->word_2c = cells;

        if (bottom != 0) {
            crop_angle = current / 8 + base_angle + 0x100;
        } else {
            crop_angle = base_angle - current / 8 + 0xff;
        }
        crop = crop_angle % cells;
        frame->number = shadow;

        LOAD_PICTURE(1, &frame->number, index);
        uint32_t sheet1 = (uint32_t)PICTURE(index);
        uint32_t sized1 = *(uint32_t *)sheet1;
        CALL_THIS(FIELD(uint32_t, sized1, SURFACE_GET_SIZE), sheet1, &frame->word_28, &frame->height);

        CELL[1] = 0;
        cell_width = frame->word_28 / frame->word_2c;
        CELL[3] = frame->height;
        frame->word_2c = cell_width;
        CELL[0] = Mul32(cell_width, crop);
        CELL[2] = Mul32(crop + 1, cell_width);

        tilt = Mul32(frame->bounce, 25) / 256;
        tilt_x = Mul32(scale, 7) / 256 + tilt;
        frame->lean_x = tilt_x;

        shadow_y = Mul32(scale, 9) / 256 + tilt;

        fit = (scale < 0x100) ? scale : 0x100;
        frame->size[0] = Mul32(fit, cell_width) / 256;
        frame->size[1] = Mul32(fit, frame->height) / 256;

        frame->number = die + 1;
        LOAD_PICTURE(2, &frame->number, index);

        surface = (int32_t)frame->target;
        frame->word_2c = *(int32_t *)(uint32_t)surface;

        y = shadow_y - frame->size[1] / 2 + (int32_t)Load32(AT(y));
        x = (int32_t)Load32(AT(x)) - frame->size[0] / 2 + frame->lean_x;

        picture = (uint32_t)PICTURE(index);
        CALL_THIS(FIELD(uint32_t, frame->word_2c, 0x4c), surface, picture, x, y, CELL, frame->size, 0u);

        die = frame->roll;
        cells = CELLS(die);
        frame->word_28 = cells;

        if (bottom != 0) {
            crop_angle = current / 8 + frame->angle + 0x100;
        } else {
            crop_angle = frame->angle - current / 8 + 0xff;
        }
        crop = crop_angle % cells;
        frame->number = die;

        LOAD_PICTURE(3, &frame->number, index);
        uint32_t sheet2 = (uint32_t)PICTURE(index);
        uint32_t sized2 = *(uint32_t *)sheet2;
        CALL_THIS(FIELD(uint32_t, sized2, SURFACE_GET_SIZE), sheet2, &frame->word_2c, &frame->angle);

        CELL[1] = 0;
        cell_width = frame->word_2c / frame->word_28;
        CELL[3] = frame->angle;

        CELL[0] = Mul32(cell_width, crop);
        CELL[2] = Mul32(crop + 1, cell_width);

        drop = Mul32(-50, frame->bounce) / 256;

        frame->size[0] = Mul32(cell_width, scale) / 256;
        frame->size[1] = Mul32(frame->angle, scale) / 256;

        frame->number = die;
        LOAD_PICTURE(4, &frame->number, index);

        y = drop - frame->size[0] / 2 + (int32_t)Load32(AT(y));
        x = (int32_t)Load32(AT(x)) - frame->size[0] / 2;

        picture = (uint32_t)PICTURE(index);
        VCALL(surface, 0x4c, picture, x, y, CELL, frame->size, 0u);
    } else {
        int32_t sheet;
        int32_t half;
        int32_t surface;
        uint32_t picture;
        int32_t x;
        int32_t y;

        frame->roll = 0x100;
        if (current > 0x2c0) {
            frame->roll = Mul32(0x300 - current, 4);
        }

        sheet = (int32_t)Load32(AT(result)) + 6;
        frame->number = sheet;

        LOAD_PICTURE(5, &frame->number, index);
        uint32_t sheet3 = (uint32_t)PICTURE(index);
        uint32_t sized3 = *(uint32_t *)sheet3;
        CALL_THIS(FIELD(uint32_t, sized3, SURFACE_GET_SIZE), sheet3, &frame->angle, &frame->word_2c);

        frame->number = 6;
        LOAD_PICTURE(6, &frame->number, index);

        surface = (int32_t)frame->target;
        half = frame->angle / 2;
        x = (int32_t)Load32(AT(x)) - half;
        y = (int32_t)Load32(AT(y)) - half;

        picture = (uint32_t)PICTURE(index);
        VCALL(surface, SURFACE_DRAW_FADED, picture, x, y, frame->roll, 0u, 0u, 0u);

        *(int32_t *)&frame->target = sheet;
        LOAD_PICTURE(7, (uint32_t *)&frame->target, index);

        half = frame->angle / 2;
        x = (int32_t)Load32(AT(x)) - half;
        y = (int32_t)Load32(AT(y)) - half;

        picture = (uint32_t)PICTURE(index);
        VCALL(surface, SURFACE_DRAW_FADED, picture, x, y, frame->roll, 0u, 0u, 0u);
    }

    current = (int32_t)Load32(AT(time));
    if (current == 0x100 || current == 0x180) {
        CALL(Sound_Play, 0x1000001c, 0);
    }
}
