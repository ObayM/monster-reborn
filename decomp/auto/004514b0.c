#include "../decomp.h"

/* updates state-driven sprite entries and queues their draw calls */
typedef struct Obj4514b0 {
    uint8_t pad0[4];                /* 0x00 */
    volatile uint8_t flag;          /* 0x04 */
    uint8_t pad1[0xb];              /* 0x05 */
    volatile int32_t state;         /* 0x10 */
    volatile int32_t x;             /* 0x14 */
    volatile int32_t y;             /* 0x18 */
    uint8_t pad2[4];                /* 0x1c */
    uint32_t * volatile vtbl20;     /* 0x20 */
    uint8_t pad3[0x24];             /* 0x24 */
    int32_t * volatile arr48;       /* 0x48 */
    uint8_t pad4[0x24];             /* 0x4c */
    void * volatile obj70;          /* 0x70 */
    uint8_t pad5[0xc];              /* 0x74 */
    uint8_t * volatile arr80;       /* 0x80 */
} Obj4514b0;
_Static_assert(offsetof(Obj4514b0, flag) == 0x04
    && offsetof(Obj4514b0, state) == 0x10
    && offsetof(Obj4514b0, x) == 0x14
    && offsetof(Obj4514b0, y) == 0x18
    && offsetof(Obj4514b0, vtbl20) == 0x20
    && offsetof(Obj4514b0, arr48) == 0x48
    && offsetof(Obj4514b0, obj70) == 0x70
    && offsetof(Obj4514b0, arr80) == 0x80, "Obj4514b0");

GAME_FN(0x4514b0, THISCALL, void, ExplosionEffect_Draw, (Obj4514b0 *self, uint32_t param2)) {
    uint8_t *gf = (uint8_t *)guest_frame();
    int32_t *slot10 = (int32_t *)(gf + 0x10);
    int32_t *slot14 = (int32_t *)(gf + 0x14);
    int32_t *slot18 = (int32_t *)(gf + 0x18);
    int32_t v = self->state;

    if (v >= 0x20 && v < 0x90) {
        int32_t t = v + 0x60;
        uint32_t sc = (uint32_t)t << 8;
        int32_t flag = t;
        if (flag > 0xff) flag = 0xff;

        *slot10 = 1;
        void *obj = self->obj70;
        uint32_t *vt70 = *(uint32_t **)obj;
        CALL_THIS(vt70[0], obj, slot10);

        uint32_t idx = (uint32_t)*slot10;
        uint8_t *base20 = (uint8_t *)self + 0x20;
        uint32_t *vt20 = self->vtbl20;
        CALL_THIS(vt20[2], base20, idx, 0xffffffffu);

        idx = (uint32_t)*slot10;
        self->arr48[idx] = 0;
        int32_t xv = self->x;
        int32_t yv = self->y;
        uint8_t *arr80p = self->arr80;
        uint32_t a2 = *(uint32_t *)(arr80p + idx * 8u + 4u);
        CALL(Sprite_DrawBlendedRotated, param2, a2, xv, yv, 0u, sc, sc, flag);
    }

    v = self->state;
    if (v >= 0x80 && v < 0xd0) {
        int32_t t5 = v * 5 - 0x280;
        int32_t idx_s = ((t5 + ((t5 >> 31) & 0x3f)) >> 6) + 2;
        if (idx_s >= 7) return;

        *slot10 = idx_s;
        void *obj = self->obj70;
        uint32_t *vt70 = *(uint32_t **)obj;
        CALL_THIS(vt70[0], obj, slot10);

        uint32_t idx = (uint32_t)*slot10;
        uint8_t *base20 = (uint8_t *)self + 0x20;
        uint32_t *vt20 = self->vtbl20;
        CALL_THIS(vt20[2], base20, idx, 0xffffffffu);

        idx = (uint32_t)*slot10;
        self->arr48[idx] = 0;
        uint8_t *arr80p = self->arr80;
        uint32_t pi = *(uint32_t *)(arr80p + idx * 8u + 4u);
        uint32_t *pvt = *(uint32_t **)pi;
        CALL_THIS(pvt[14], pi, slot18, slot14);

        int32_t l1 = *slot14;
        int32_t yv = self->y;
        int32_t half_y = (l1 - (l1 >> 31)) >> 1;
        int32_t ycenter = yv - half_y;

        int32_t l2 = *slot18;
        int32_t xv = self->x;
        int32_t half_x = (l2 - (l2 >> 31)) >> 1;
        int32_t xcenter = xv - half_x;

        uint32_t *p2vt = *(uint32_t **)param2;
        CALL_THIS(p2vt[10], param2, pi, (uint32_t)xcenter, (uint32_t)ycenter, 0u, 0u, 0u);
    }

    v = self->state;
    *slot18 = v;
    if (v >= 0xd0) {
        self->flag = 0;
    }
    if (v >= 0x80) return;

    {
        uint32_t sc = ((uint32_t)v + 0x80u) << 8;
        uint32_t tabidx = (((uint32_t)v) - 0x40u) & 0x1ffu;
        int32_t val = *(int32_t *)(ADDR(Math_Cosines) + tabidx * 4u);
        val = val >> 8;
        if (val > 0xff) val = 0xff;

        *slot10 = 0;
        void *obj = self->obj70;
        uint32_t *vt70 = *(uint32_t **)obj;
        CALL_THIS(vt70[0], obj, slot10);

        uint32_t idx = (uint32_t)*slot10;
        uint8_t *base20 = (uint8_t *)self + 0x20;
        uint32_t *vt20 = self->vtbl20;
        CALL_THIS(vt20[2], base20, idx, 0xffffffffu);

        idx = (uint32_t)*slot10;
        int32_t angle = *slot18;
        self->arr48[idx] = 0;
        int32_t xv = self->x;
        int32_t yv = self->y;
        uint8_t *arr80p = self->arr80;
        uint32_t a2 = *(uint32_t *)(arr80p + idx * 8u + 4u);
        CALL(Sprite_DrawBlendedRotated, param2, a2, xv, yv, (uint32_t)angle, sc, sc, val);
    }
}
