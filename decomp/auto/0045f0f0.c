#include "../types/asset_list.h"
#include "../cards.h"
#include "../types/janken.h"
#include "../pictures.h"
#include "../types/surface.h"

/* where the layout puts picture n, as x * 1000 + y */
#define SPOT(n) (((AssetEntry *)self->pictures.list.names)[n].priority)

static int32_t Janken_Div256(int32_t value) {
    return (value + ((value >> 31) & 0xff)) >> 8;
}

static int32_t Janken_Half(int32_t value) {
    return (value - (value >> 31)) >> 1;
}

/* has the list load picture n, then marks it as just used */
static int32_t Janken_Load(Janken *self, int32_t n) {
    volatile int32_t number = n;
    ImageList *images = &self->pictures.list;
    void *picker = images->ref.obj;
    VCALL(picker, 0x00, &number);
    VCALL(images, 0x08, (uint32_t)number, 0xffffffff);
    FIELD(int32_t *, images, 0x28)[number] = 0;
    return number;
}

static uint32_t Janken_Picture(Janken *self, int32_t n) {
    OwnedPtr *images = (OwnedPtr *)self->pictures.list.images.first;
    return (uint32_t)images[n].ptr;
}

static uint32_t Janken_DrawAtSpot(Janken *self, Surface *dst, int32_t n) {
    int32_t spot = SPOT(n);
    int32_t number = Janken_Load(self, n);
    uint32_t picture = Janken_Picture(self, number);
    return VCALL(dst, 0x4c, picture, (uint32_t)(spot / 1000), (uint32_t)(spot % 1000), 0, 0, 0);
}

/* draws the two reels of hands, the frames that slide in over them and the labels */
GAME_FN(0x45f0f0, THISCALL, uint32_t, Janken_DrawReels, (Janken *self, Surface *dst)) {
    volatile int32_t out_a, out_b;
    void *device = (void *)(self->game + 0x248);
    VCALL(device, 0x04, &out_a, &out_b);

    int32_t mode = self->state;
    int32_t shift = 0;
    int32_t alpha = 0x100;
    if (mode == 3) {
        int32_t timer = self->timer;
        int32_t magnitude = (timer ^ (timer >> 31)) - (timer >> 31);
        int32_t amount = magnitude > 0x80 ? 0x80 : magnitude;
        int32_t center = 0x190 - self->card_width;
        int32_t scaled;
        center = Janken_Half(center);
        scaled = (int32_t)((uint32_t)center * (uint32_t)amount) * 2;
        shift = Janken_Div256(scaled);
        alpha = (0x80 - amount) * 2;
    }
    if (mode > 3) {
        int32_t center = 0x190 - self->card_width;
        alpha = 0;
        shift = Janken_Half(center);
    }

    int32_t scroll = self->my_scroll;
    int32_t card_width = self->card_width;
    int32_t scroll_pixels = Janken_Div256(scroll);
    int32_t index = scroll_pixels / card_width;
    int32_t x = (-scroll_pixels) % card_width;
    while (x < 0x320) {
        int32_t current = self->other_pick;
        int32_t icon = (current == index) + 0x19;
        int32_t offset = 0;
        if (index < current) offset = shift;
        if (index > current) offset = -shift;
        if (current == index && alpha < 0x100) {
            if (alpha != 0) {
                uint32_t image = CALL(ImageList_Get, &self->pictures.list, (uint32_t)icon);
                VCALL(dst, 0x18, image, (uint32_t)(offset - self->card_width - x + 0x320),
                      self->upper_top, (uint32_t)alpha, 0, 0, 0);
            }
        } else {
            int32_t slot = Janken_Load(self, icon);
            uint32_t sprite = Janken_Picture(self, slot);
            VCALL(dst, SURFACE_DRAW, sprite, (uint32_t)(offset - self->card_width - x + 0x320),
                  self->upper_top, 0, 0, 0);
        }
        x += self->card_width;
        index++;
    }

    scroll = self->their_scroll;
    card_width = self->card_width;
    scroll_pixels = Janken_Div256(scroll);
    index = scroll_pixels / card_width;
    x = (-scroll_pixels) % card_width;
    while (x < 0x320) {
        int32_t current = self->pick;
        int32_t icon = (index % 3 + 2) * 5;
        int32_t offset = 0;
        if (index < current) offset = -shift;
        if (index > current) offset = shift;
        if (current == index) {
            int32_t state = self->state;
            int32_t flag = (state == 2 || (state == 1 && self->their_target != 0)) ? 1 : 0;
            icon += flag + 1;
        }
        if (current == index && alpha < 0x100) {
            if (alpha != 0) {
                int32_t slot = Janken_Load(self, icon);
                uint32_t sprite = Janken_Picture(self, slot);
                VCALL(dst, 0x18, sprite, (uint32_t)(offset + x), self->lower_top, (uint32_t)alpha, 0, 0, 0);
            }
        } else {
            int32_t slot = Janken_Load(self, icon);
            uint32_t sprite = Janken_Picture(self, slot);
            VCALL(dst, SURFACE_DRAW, sprite, (uint32_t)(offset + x), self->lower_top, 0, 0, 0);
        }
        x += self->card_width;
        index++;
    }

    mode = self->state;
    if (mode >= 5) {
        int32_t extent;
        if (mode == 5) {
            int32_t value = (0x80 - self->timer) * 2;
            extent = value < 0 ? 0 : value;
        } else {
            extent = 0;
        }
        if (mode == 5 && self->timer < 0x80) {
            int32_t product = extent * 200;
            int32_t slide = Janken_Div256(product);
            int32_t left = 200 - slide;
            int32_t right = slide + 0x226;
            int32_t slot = Janken_Load(self, 0x21);
            uint32_t sprite = Janken_Picture(self, slot);
            CALL(Sprite_DrawRotated, dst, sprite, (uint32_t)left, self->upper_top, 0x5a, 0x10000);

            slot = Janken_Load(self, 0x21);
            sprite = Janken_Picture(self, slot);
            CALL(Sprite_DrawRotated, dst, sprite, (uint32_t)left, self->lower_top, 0x5a, 0x10000);

            slot = Janken_Load(self, 0x21);
            sprite = Janken_Picture(self, slot);
            CALL(Sprite_DrawRotated, dst, sprite, (uint32_t)right, self->upper_top, 0x5a, 0x10000);

            slot = Janken_Load(self, 0x21);
            sprite = Janken_Picture(self, slot);
            CALL(Sprite_DrawRotated, dst, sprite, (uint32_t)right, self->lower_top, 0x5a, 0x10000);
        }

        {
            int32_t product = extent * 200;
            int32_t slide = Janken_Div256(product);
            int32_t stat_x = SPOT(0x27);
            int32_t slot = Janken_Load(self, 0x27);
            uint32_t sprite = Janken_Picture(self, slot);
            VCALL(dst, SURFACE_COPY_KEYED, sprite, (uint32_t)(-slide - stat_x / 1000), self->upper_top, 0, 0, 0);

            stat_x = SPOT(0x27);
            slot = Janken_Load(self, 0x27);
            sprite = Janken_Picture(self, slot);
            VCALL(dst, SURFACE_COPY_KEYED, sprite, (uint32_t)(-slide - stat_x / 1000), self->lower_top, 0, 0, 0);

            int32_t stat_y = SPOT(0x28);
            slot = Janken_Load(self, 0x28);
            sprite = Janken_Picture(self, slot);
            VCALL(dst, SURFACE_COPY_KEYED, sprite, (uint32_t)(slide - stat_y / 1000 + self->right),
                  self->upper_top, 0, 0, 0);

            stat_y = SPOT(0x28);
            slot = Janken_Load(self, 0x28);
            sprite = Janken_Picture(self, slot);
            VCALL(dst, SURFACE_COPY_KEYED, sprite, (uint32_t)(slide - stat_y / 1000 + self->right),
                  self->lower_top, 0, 0, 0);
        }
    }

    Janken_DrawAtSpot(self, dst, 0);
    Janken_DrawAtSpot(self, dst, 3);
    Janken_DrawAtSpot(self, dst, 2);
    return Janken_DrawAtSpot(self, dst, 5);
}
