#include "../decomp.h"

typedef struct ExplosionEffect {
    uint8_t pad0[4];                /* 0x00 */
    volatile uint8_t active;        /* 0x04 */
    uint8_t pad1[0xb];              /* 0x05 */
    volatile int32_t timer;         /* 0x10 */
    volatile int32_t x;             /* 0x14 */
    volatile int32_t y;             /* 0x18 */
    uint8_t pad2[4];                /* 0x1c */
    uint32_t *volatile vtbl20;      /* 0x20 */
    uint8_t pad3[0x24];             /* 0x24 */
    int32_t *volatile slots;        /* 0x48 */
    uint8_t pad4[0x24];             /* 0x4c */
    void *volatile anim;            /* 0x70 */
    uint8_t pad5[0xc];              /* 0x74 */
    uint8_t *volatile frames;       /* 0x80 */
} ExplosionEffect;
_Static_assert(offsetof(ExplosionEffect, active) == 0x04
    && offsetof(ExplosionEffect, timer) == 0x10
    && offsetof(ExplosionEffect, x) == 0x14
    && offsetof(ExplosionEffect, y) == 0x18
    && offsetof(ExplosionEffect, vtbl20) == 0x20
    && offsetof(ExplosionEffect, slots) == 0x48
    && offsetof(ExplosionEffect, anim) == 0x70
    && offsetof(ExplosionEffect, frames) == 0x80, "ExplosionEffect");

/* updates state-driven sprite entries and queues their draw calls */
GAME_FN(0x4514b0, THISCALL, void, ExplosionEffect_Draw, (ExplosionEffect *self, uint32_t context)) {
    uint8_t *gf = (uint8_t *)guest_frame();
    int32_t *out_slot = (int32_t *)(gf + 0x10);
    int32_t *out_height = (int32_t *)(gf + 0x14);
    int32_t *out_width = (int32_t *)(gf + 0x18);
    int32_t timer = self->timer;

    if (timer >= 0x20 && timer < 0x90) {
        int32_t fade = timer + 0x60;
        uint32_t scale = (uint32_t)fade << 8;
        int32_t alpha = fade;
        if (alpha > 0xff) alpha = 0xff;

        *out_slot = 1;
        void *anim = self->anim;
        uint32_t *anim_vtbl = *(uint32_t **)anim;
        CALL_THIS(anim_vtbl[0], anim, out_slot);

        uint32_t slot = (uint32_t)*out_slot;
        uint8_t *embedded = (uint8_t *)self + 0x20;
        uint32_t *embedded_vtbl = self->vtbl20;
        CALL_THIS(embedded_vtbl[2], embedded, slot, 0xffffffffu);

        slot = (uint32_t)*out_slot;
        self->slots[slot] = 0;
        int32_t x = self->x;
        int32_t y = self->y;
        uint8_t *frames = self->frames;
        uint32_t sprite = *(uint32_t *)(frames + slot * 8u + 4u);
        CALL(Sprite_DrawBlendedRotated, context, sprite, x, y, 0u, scale, scale, alpha);
    }

    timer = self->timer;
    if (timer >= 0x80 && timer < 0xd0) {
        int32_t t5 = timer * 5 - 0x280;
        int32_t frame = ((t5 + ((t5 >> 31) & 0x3f)) >> 6) + 2;
        if (frame >= 7) return;

        *out_slot = frame;
        void *anim = self->anim;
        uint32_t *anim_vtbl = *(uint32_t **)anim;
        CALL_THIS(anim_vtbl[0], anim, out_slot);

        uint32_t slot = (uint32_t)*out_slot;
        uint8_t *embedded = (uint8_t *)self + 0x20;
        uint32_t *embedded_vtbl = self->vtbl20;
        CALL_THIS(embedded_vtbl[2], embedded, slot, 0xffffffffu);

        slot = (uint32_t)*out_slot;
        self->slots[slot] = 0;
        uint8_t *frames = self->frames;
        uint32_t sprite = *(uint32_t *)(frames + slot * 8u + 4u);
        uint32_t *sprite_vtbl = *(uint32_t **)sprite;
        CALL_THIS(sprite_vtbl[14], sprite, out_width, out_height);

        int32_t height = *out_height;
        int32_t y = self->y;
        int32_t half_height = (height - (height >> 31)) >> 1;
        int32_t ycenter = y - half_height;

        int32_t width = *out_width;
        int32_t x = self->x;
        int32_t half_width = (width - (width >> 31)) >> 1;
        int32_t xcenter = x - half_width;

        uint32_t *context_vtbl = *(uint32_t **)context;
        CALL_THIS(context_vtbl[10], context, sprite, (uint32_t)xcenter, (uint32_t)ycenter, 0u, 0u, 0u);
    }

    timer = self->timer;
    *out_width = timer;
    if (timer >= 0xd0) {
        self->active = 0;
    }
    if (timer >= 0x80) return;

    {
        uint32_t scale = ((uint32_t)timer + 0x80u) << 8;
        uint32_t cosine_index = ((uint32_t)timer - 0x40u) & 0x1ffu;
        int32_t alpha = *(int32_t *)(ADDR(Math_Cosines) + cosine_index * 4u);
        alpha = alpha >> 8;
        if (alpha > 0xff) alpha = 0xff;

        *out_slot = 0;
        void *anim = self->anim;
        uint32_t *anim_vtbl = *(uint32_t **)anim;
        CALL_THIS(anim_vtbl[0], anim, out_slot);

        uint32_t slot = (uint32_t)*out_slot;
        uint8_t *embedded = (uint8_t *)self + 0x20;
        uint32_t *embedded_vtbl = self->vtbl20;
        CALL_THIS(embedded_vtbl[2], embedded, slot, 0xffffffffu);

        slot = (uint32_t)*out_slot;
        int32_t angle = *out_width;
        self->slots[slot] = 0;
        int32_t x = self->x;
        int32_t y = self->y;
        uint8_t *frames = self->frames;
        uint32_t sprite = *(uint32_t *)(frames + slot * 8u + 4u);
        CALL(Sprite_DrawBlendedRotated, context, sprite, x, y, (uint32_t)angle, scale, scale, alpha);
    }
}
