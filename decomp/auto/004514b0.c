#include "../types/image_list.h"
#include "../pictures.h"
#include "../types/surface.h"

/* the explosion, as far as drawing it goes; from 0x20 on it is the Layout of its pictures */
typedef struct Explosion {
    uint32_t vtbl;                   /* 0x00 */
    volatile uint8_t active;         /* 0x04 */
    uint8_t unknown_05[0x0b];
    volatile int32_t time;           /* 0x10 */
    volatile int32_t x;              /* 0x14 */
    volatile int32_t y;              /* 0x18 */
    uint32_t unknown_1c;
    uint32_t *volatile pictures;     /* 0x20  the Layout's vtable */
    uint8_t unknown_24[0x24];
    int32_t *volatile ages;          /* 0x48 */
    uint8_t unknown_4c[0x24];
    void *volatile picker;           /* 0x70 */
    uint8_t unknown_74[0x0c];
    OwnedPtr *volatile images;       /* 0x80 */
} Explosion;
_Static_assert(offsetof(Explosion, pictures) == 0x20 && offsetof(Explosion, images) == 0x80, "Explosion");

/* has the list load the picture for the number in the slot, leaving the number in id */
#define LOAD_PICTURE(number) \
    void *picker = self->picker; \
    VCALL(picker, 0, number); \
    uint32_t id = (uint32_t)*(number); \
    void *list = &self->pictures; \
    uint32_t *table = self->pictures; \
    CALL_THIS(table[2], list, id, 0xffffffff); \
    id = (uint32_t)*(number)

/* draws the flash, then the burst frame by frame, then the glow; the explosion ends at time 0xd0 */
GAME_FN(0x4514b0, THISCALL, void, ExplosionEffect_Draw, (Explosion *self, uint32_t dst)) {
    uint8_t *gf = (uint8_t *)guest_frame();
    int32_t *number = (int32_t *)(gf + 0x10);
    int32_t *height = (int32_t *)(gf + 0x14);
    int32_t *width = (int32_t *)(gf + 0x18);
    int32_t time = self->time;

    if (time >= 0x20 && time < 0x90) {
        int32_t fade = time + 0x60;
        uint32_t scale = (uint32_t)fade << 8;
        int32_t alpha = fade;
        if (alpha > 0xff) alpha = 0xff;

        *number = 1;
        LOAD_PICTURE(number);
        self->ages[id] = 0;
        int32_t x = self->x;
        int32_t y = self->y;
        void *image = self->images[id].ptr;
        CALL(Sprite_DrawBlendedRotated, dst, image, x, y, 0, scale, scale, alpha);
    }

    time = self->time;
    if (time >= 0x80 && time < 0xd0) {
        int32_t t5 = time * 5 - 0x280;
        int32_t frame = ((t5 + ((t5 >> 31) & 0x3f)) >> 6) + 2;
        if (frame >= 7) return;

        *number = frame;
        LOAD_PICTURE(number);
        self->ages[id] = 0;
        void *image = self->images[id].ptr;
        VCALL(image, SURFACE_GET_SIZE, width, height);

        int32_t tall = *height;
        int32_t top = self->y - tall / 2;
        int32_t wide = *width;
        int32_t left = self->x - wide / 2;
        VCALL(dst, 0x28, image, left, top, 0, 0, 0);
    }

    time = self->time;
    *width = time;
    if (time >= 0xd0) {
        self->active = 0;
    }
    if (time >= 0x80) return;

    {
        uint32_t scale = ((uint32_t)time + 0x80u) << 8;
        int32_t alpha = EASE((uint32_t)time - 0x40u) >> 8;
        if (alpha > 0xff) alpha = 0xff;

        *number = 0;
        LOAD_PICTURE(number);
        int32_t angle = *width;
        self->ages[id] = 0;
        int32_t x = self->x;
        int32_t y = self->y;
        void *image = self->images[id].ptr;
        CALL(Sprite_DrawBlendedRotated, dst, image, x, y, angle, scale, scale, alpha);
    }
}
