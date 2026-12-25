#include "../types/janken.h"

static int32_t Janken_BindSlot(Janken *self, int32_t id) {
    volatile int32_t slot = id;
    ImageList *images = &self->pictures.list;
    uint8_t *binder = FIELD(uint8_t *, self, 0x60);
    VCALL(binder, 0x00, &slot);
    VCALL(images, 0x08, (uint32_t)slot, 0xffffffff);
    FIELD(int32_t *, self, 0x38)[slot] = 0;
    return slot;
}

static uint32_t Janken_SpriteAt(Janken *self, int32_t slot) {
    OwnedPtr *images = (OwnedPtr *)self->pictures.list.images.first;
    return (uint32_t)(uintptr_t)images[slot].ptr;
}

static uint32_t Janken_DrawStat(Janken *self, uint8_t *surf, int32_t icon, int32_t stat_offset) {
    int32_t value = FIELD(int32_t, (uint8_t *)(uintptr_t)self->pictures.list.names, stat_offset);
    int32_t slot = Janken_BindSlot(self, icon);
    uint32_t sprite = Janken_SpriteAt(self, slot);
    return VCALL(surf, 0x4c, sprite, (uint32_t)(value / 1000), (uint32_t)(value % 1000), 0, 0, 0);
}

/* draws the scrolling card strip / background and the stat numbers onto a surface */
GAME_FN(0x45f0f0, THISCALL, uint32_t, Janken_DrawReels, (Janken *self, uint8_t *surf)) {
    volatile int32_t out_a, out_b;
    uint8_t *device = (uint8_t *)(uintptr_t)self->game + 0x248;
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
        center = (center - (center >> 31)) >> 1;
        scaled = (int32_t)((uint32_t)center * (uint32_t)amount) * 2;
        shift = (scaled + ((scaled >> 31) & 0xff)) >> 8;
        alpha = (0x80 - amount) * 2;
    }
    if (mode > 3) {
        int32_t center = 0x190 - self->card_width;
        alpha = 0;
        shift = (center - (center >> 31)) >> 1;
    }

    int32_t scroll = self->my_scroll;
    int32_t card_width = self->card_width;
    int32_t scroll_pixels = (scroll + ((scroll >> 31) & 0xff)) >> 8;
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
                VCALL(surf, 0x18, image, (uint32_t)(offset - self->card_width - x + 0x320),
                      self->upper_top, (uint32_t)alpha, 0, 0, 0);
            }
        } else {
            int32_t slot = Janken_BindSlot(self, icon);
            uint32_t sprite = Janken_SpriteAt(self, slot);
            VCALL(surf, 0x0c, sprite, (uint32_t)(offset - self->card_width - x + 0x320),
                  self->upper_top, 0, 0, 0);
        }
        x += self->card_width;
        index++;
    }

    scroll = self->their_scroll;
    card_width = self->card_width;
    scroll_pixels = (scroll + ((scroll >> 31) & 0xff)) >> 8;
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
                int32_t slot = Janken_BindSlot(self, icon);
                uint32_t sprite = Janken_SpriteAt(self, slot);
                VCALL(surf, 0x18, sprite, (uint32_t)(offset + x), self->lower_top, (uint32_t)alpha, 0, 0, 0);
            }
        } else {
            int32_t slot = Janken_BindSlot(self, icon);
            uint32_t sprite = Janken_SpriteAt(self, slot);
            VCALL(surf, 0x0c, sprite, (uint32_t)(offset + x), self->lower_top, 0, 0, 0);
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
            int32_t slide = (product + ((product >> 31) & 0xff)) >> 8;
            int32_t left = 200 - slide;
            int32_t right = slide + 0x226;
            int32_t slot = Janken_BindSlot(self, 0x21);
            uint32_t sprite = Janken_SpriteAt(self, slot);
            CALL(Sprite_DrawRotated, surf, sprite, (uint32_t)left, self->upper_top, 0x5a, 0x10000);

            slot = Janken_BindSlot(self, 0x21);
            sprite = Janken_SpriteAt(self, slot);
            CALL(Sprite_DrawRotated, surf, sprite, (uint32_t)left, self->lower_top, 0x5a, 0x10000);

            slot = Janken_BindSlot(self, 0x21);
            sprite = Janken_SpriteAt(self, slot);
            CALL(Sprite_DrawRotated, surf, sprite, (uint32_t)right, self->upper_top, 0x5a, 0x10000);

            slot = Janken_BindSlot(self, 0x21);
            sprite = Janken_SpriteAt(self, slot);
            CALL(Sprite_DrawRotated, surf, sprite, (uint32_t)right, self->lower_top, 0x5a, 0x10000);
        }

        {
            int32_t product = extent * 200;
            int32_t slide = (product + ((product >> 31) & 0xff)) >> 8;
            int32_t stat_x = FIELD(int32_t, (uint8_t *)(uintptr_t)self->pictures.list.names, 0x13c);
            int32_t slot = Janken_BindSlot(self, 0x27);
            uint32_t sprite = Janken_SpriteAt(self, slot);
            VCALL(surf, 0x08, sprite, (uint32_t)(-slide - stat_x / 1000), self->upper_top, 0, 0, 0);

            stat_x = FIELD(int32_t, (uint8_t *)(uintptr_t)self->pictures.list.names, 0x13c);
            slot = Janken_BindSlot(self, 0x27);
            sprite = Janken_SpriteAt(self, slot);
            VCALL(surf, 0x08, sprite, (uint32_t)(-slide - stat_x / 1000), self->lower_top, 0, 0, 0);

            int32_t stat_y = FIELD(int32_t, (uint8_t *)(uintptr_t)self->pictures.list.names, 0x144);
            slot = Janken_BindSlot(self, 0x28);
            sprite = Janken_SpriteAt(self, slot);
            VCALL(surf, 0x08, sprite, (uint32_t)(slide - stat_y / 1000 + self->right),
                  self->upper_top, 0, 0, 0);

            stat_y = FIELD(int32_t, (uint8_t *)(uintptr_t)self->pictures.list.names, 0x144);
            slot = Janken_BindSlot(self, 0x28);
            sprite = Janken_SpriteAt(self, slot);
            VCALL(surf, 0x08, sprite, (uint32_t)(slide - stat_y / 1000 + self->right),
                  self->lower_top, 0, 0, 0);
        }
    }

    Janken_DrawStat(self, surf, 0, 0x4);
    Janken_DrawStat(self, surf, 3, 0x1c);
    Janken_DrawStat(self, surf, 2, 0x14);
    return Janken_DrawStat(self, surf, 5, 0x2c);
}
