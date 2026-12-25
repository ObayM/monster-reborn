/* Coin toss */
#include "../types/asset_list.h"
#include "../types/card_view.h"
#include "../pictures.h"

/* constructor for the duel effect coin object */
GAME_FN(0x4571d0, THISCALL, uint32_t, CoinEffect_Construct,
        (uint8_t *self, uint32_t place, uint32_t pos_y, uint32_t pos_z, uint32_t pos_x))
{
    struct {
        uint8_t unused_00[0x12];
        uint8_t file_alloc;
        uint8_t folder_alloc;
        int width;
        uint32_t held;          /* the layout, then the file name's string */
        int height;
        uint8_t unused_20[8];
        uint32_t folder[4];
        uint32_t file[4];
        uint8_t unused_48[0x10];
        int picture;
    } *frame = (void *)guest_frame();
    Layout *pictures = (Layout *)(self + 0x28);
    Surface *canvas = (Surface *)(self + 0xb4);
    CardSpot *spot = (CardSpot *)place;

    CALL(ScreenObject_Construct, self, 1);
    frame->held = (uint32_t)pictures;
    CALL(ImageList_ConstructBase, &pictures->list);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = (uint8_t)place;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);
    CALL(Surface_Construct, canvas);
    FIELD(uint32_t, self, 0) = ADDR(CoinEffect_Vtable);

    frame->held = CALL(String_Construct, frame->file, STR(0x5eba6c, "duel/effect/coin.txt"), &frame->file_alloc);
    uint32_t folder = CALL(String_Construct, frame->folder, STR(0x5eb5e0, "Mege/y/"), &frame->folder_alloc);
    uint32_t file = frame->held;
    uint32_t path[4];
    CALL(String_Concat, path, folder, file);
    VCALL(&pictures->list, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, frame->folder, 1);
    CALL(String_Tidy, frame->file, 1);

    FIELD(uint32_t, self, 0x0c) = 0x110;
    FIELD(int32_t, self, 0x10) = -0x80;
    uint64_t at = CALL64(Place_GetScreenPos, spot->player, spot->place, spot->index);
    FIELD(uint32_t, self, 0x20) = (uint32_t)at;
    FIELD(uint32_t, self, 0x24) = (uint32_t)(at >> 32);
    FIELD(uint32_t, self, 0x18) = pos_y;
    FIELD(uint32_t, self, 0x14) = pos_x;
    FIELD(uint32_t, self, 0x1c) = pos_z;

    uint32_t tag = (uint32_t)pictures->list.ref.obj;
    frame->picture = 0;
    VCALL(tag, 0, &frame->picture);
    VCALL(&pictures->list, ASSETLIST_USE, frame->picture, -1);
    int i = frame->picture;
    ((int *)((AssetList *)&pictures->list)->age.data)[i] = 0;
    uint32_t shown = (uint32_t)((OwnedPtr *)pictures->list.images.first)[i].ptr;
    PICTURE_SIZE(shown, &frame->width, &frame->height);

    /* the picture is a strip of as many frames as the table's first line says */
    int frame_width = frame->width / ((AssetList *)&pictures->list)->entries[0].priority;
    int height = frame->height;
    frame->width = frame_width;
    VCALL(canvas, SURFACE_CREATE_CLEARED, frame_width, height, 1);
    canvas->keep_pixels = 1;
    return (uint32_t)self;
}

GAME_DELETE(0x4573b0, CoinEffect_Delete, CoinEffect_Destruct)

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

/* destroys the frame surface, the coin pictures and the base object */
GAME_FN(0x4573d0, THISCALL, uint32_t, CoinEffect_Destruct, (uint8_t *self)) {
    CALL(Surface_Destruct, self + 0xb4);
    free_layout((Layout *)(self + 0x28));
    return CALL(ScreenObject_Destruct, self);
}

/* Moves the cursor 8 steps on and sets the flag while it is short of a shifted bound */
GAME_FN(0x457500, THISCALL, void, CoinEffect_Update, (uint8_t *self)) {
    int32_t cursor = FIELD(int32_t, self, 0x10) + 8;
    int32_t bound = (FIELD(int32_t, self, 0x14) + 4) << 7;
    FIELD(int32_t, self, 0x10) = cursor;
    FIELD(uint8_t, self, 0x4) = cursor < bound;
}

/* coins tossed one by one into a row */
typedef struct CoinEffect {
    uint32_t vtbl;              /* 0x00 */
    uint8_t active;             /* 0x04 */
    uint8_t unknown_05[0x0b];
    int32_t time;               /* 0x10  a coin is thrown every 0x80 */
    int32_t count;              /* 0x14 */
    int32_t heads;              /* 0x18  a bit for each coin's side */
    int32_t marked_side;        /* 0x1c  coins that land on it shine */
    int32_t from_x;             /* 0x20 */
    int32_t from_y;             /* 0x24 */
    Layout pictures;            /* 0x28  each one's second number is its count of cells */
    uint8_t canvas[1];          /* 0xb4  a Surface the shine is mixed on */
} CoinEffect;
_Static_assert(offsetof(CoinEffect, pictures) == 0x28 && offsetof(CoinEffect, canvas) == 0xb4, "CoinEffect");

#define CELLS(number) (((AssetEntry *)self->pictures.list.names)[number].priority)

static uint32_t picture_at(Layout *list, int i) { return picture(list, &i); }

/* draws the coins tossed one by one: each flies spinning to its spot in the row and lands, with sparkles for the marked side */
GAME_FN(0x457520, THISCALL, void, CoinEffect_Draw, (CoinEffect *self, uint32_t dst))
{
    Layout *list = &self->pictures;
    int base = self->time - (self->count + 4) * 0x80, w, h;
    uint32_t pic = picture_at(list, 0);
    PICTURE_SIZE(pic, &w, &h);
    w /= CELLS(0);

    guest_shift(-4);
    for (int k = 0; k < self->count; k++) {
        int t = self->time - k * 0x80, side = (self->heads >> (k & 31)) & 1;
        int ease = t >= 0 && t < 0x100 ? EASE(t - 0x80) >> 7 : 0;
        int scale = ease / 2 + 0x100, x, y;

        if (t == 0) CALL(Sound_Play, 0x1000001d, 0);
        if (t < 0) {
            y = self->from_y;
            x = self->from_x;
        } else if (t <= 0x100) {
            int target = (100 - self->count * 100) / 2 + k * 100 + GAME_VAR(int, 0x5db570);
            x = (self->from_x * (0x100 - t) + target * t) / 256;
            y = (self->from_y * (0x100 - t) + 300 * t) / 256;
        } else {
            y = 300;
            x = (100 - self->count * 100) / 2 + k * 100 + GAME_VAR(int, 0x5db570);
        }

        if (t > 0 && t < 0x100) {
            static const int spin[14] = { 1, 2, 3, 3, 2, 1, 0, 1, 2, 3, 3, 2, 1, 0 };
            int n = CELLS(0);
            int frame = ((side ? n * 5 : n / 2 + n * 4) * t / 256 + 6) % n;
            int fw, fh;

            pic = picture_at(list, 1);
            PICTURE_SIZE(pic, &fw, &fh);
            fw /= CELLS(1);
            int lift = ease * 25 / 256;
            struct rect glow = { spin[frame] * fw, 0, (spin[frame] + 1) * fw, fh };
            pic = picture_at(list, 1);
            VCALL(dst, 0x4c, pic, x + lift - fw / 2, y + lift - fh / 2, &glow, 0, 0);

            int sink = ease * -50 / 256;
            struct rect coin = { frame * w, 0, (frame + 1) * w, h };
            int size[2] = { scale * w / 256, scale * h / 256 };
            pic = picture_at(list, 0);
            VCALL(dst, 0x4c, pic, x - size[0] / 2, y + sink - size[0] / 2, &coin, size, 0);
        } else if (t > -0x80) {
            int alpha = 0x100, fw, fh;
            if (t < -0x40) alpha = t * 4 + 0x200;
            else if (base > -0x40) alpha = base * -4;

            pic = picture_at(list, 1);
            PICTURE_SIZE(pic, &fw, &fh);
            fw /= CELLS(1);
            struct rect shadow = { 0, 0, fw, fh };
            pic = picture_at(list, 1);
            DRAW_FADED(dst, pic, x - fw / 2 + 1, y - fw / 2 + 1, alpha, &shadow, 0);

            int frame = t > 0 && !side ? 13 : 6;
            struct rect coin = { frame * w, 0, (frame + 1) * w, h };
            pic = picture_at(list, 0);
            DRAW_FADED(dst, pic, x - w / 2, y - w / 2, alpha, &coin, 0);

            if (t >= 0x100 && t < 0x140) {
                int grow = t * 2 - 0x100, fade = (0x140 - t) * 4;
                pic = picture_at(list, 2);
                PICTURE_SIZE(pic, &fw, &fh);
                int size[2] = { fw * grow / 256, fh * grow / 256 };
                pic = picture_at(list, 2);
                DRAW_FADED(dst, pic, x - size[0] / 2, y - size[1] / 2, fade, 0, size);
            }

            if (side != self->marked_side) continue;

            if (base >= -0x140 && base < -0xc0) {
                int shine_w, shine_h, glint_w, glint_h;
                void *canvas = self->canvas;
                pic = picture_at(list, 3);
                PICTURE_SIZE(pic, &shine_w, &shine_h);
                pic = picture_at(list, 4);
                PICTURE_SIZE(pic, &glint_w, &glint_h);
                CALL(Surface_FillRect, canvas, 0);
                pic = picture_at(list, 4);
                CALL(Surface_BlitConvert, canvas, pic, (shine_w + glint_w) * (base * 2 + 0x280) / 256 - glint_w, 0, 0, 0, 0);
                pic = picture_at(list, 3);
                VCALL(canvas, 0x94, pic, 0, 0xff, 0, 0xff, 0);
                VCALL(dst, SURFACE_ADD, canvas, x - shine_w / 2, y - shine_w / 2, 0, 0, 0);
            }

            for (int n = 0; n < 5; n++) {
                static const int twinkle[8] = { 3, 2, 1, 0, 0, 1, 2, 3 };
                int age = base + 0x100 - n * 0x10, sw, sh;
                if (age < 0 || age >= 0x40) continue;
                pic = picture_at(list, 5);
                PICTURE_SIZE(pic, &sw, &sh);
                sw /= CELLS(5);
                int col = twinkle[age / 8];
                struct rect part = { col * sw, 0, (col + 1) * sw, sh };
                pic = picture_at(list, 5);
                VCALL(dst, 0x4c, pic, n * w / 4 - sw / 2 - w / 2 + x,
                          (n * 3 + k * 2) % 8 * h / 8 - sh / 2 - h / 2 + y, &part, 0, 0);
            }
        }
    }
    guest_shift(4);
}
