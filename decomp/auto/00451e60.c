#include "../decomp.h"

typedef struct GfxSub {
    uint32_t vtbl;    /* 0x00 */
    uint32_t device;  /* 0x04 */
    uint32_t next;    /* 0x08 */
    uint32_t prev;    /* 0x0c */
} GfxSub;
_Static_assert(offsetof(GfxSub, vtbl) == 0x00 && offsetof(GfxSub, device) == 0x04 &&
               offsetof(GfxSub, next) == 0x08 && offsetof(GfxSub, prev) == 0x0c, "GfxSub");

typedef struct GfxRoot {
    uint8_t pad_000[0x3b0];
    GfxSub sub;       /* 0x3b0 */
} GfxRoot;
_Static_assert(offsetof(GfxRoot, sub) == 0x3b0, "GfxRoot");

typedef struct Obj {
    uint8_t  pad_000[0x04];
    uint8_t  flag04;       /* 0x04 */
    uint8_t  pad_005[0x0b];
    uint32_t field10;      /* 0x10 */
    uint32_t pad_014;      /* 0x14 */
    uint32_t field18;      /* 0x18 */
    uint32_t inner_vtbl;   /* 0x1c */
    uint8_t  pad_020[0x24];
    uint32_t arr44;        /* 0x44 */
    uint8_t  pad_048[0x24];
    uint32_t field6c;      /* 0x6c */
    uint8_t  pad_070[0x0c];
    uint32_t arr7c;        /* 0x7c */
} Obj;
_Static_assert(offsetof(Obj, flag04) == 0x04 && offsetof(Obj, field10) == 0x10 &&
               offsetof(Obj, field18) == 0x18 && offsetof(Obj, inner_vtbl) == 0x1c &&
               offsetof(Obj, arr44) == 0x44 && offsetof(Obj, field6c) == 0x6c &&
               offsetof(Obj, arr7c) == 0x7c, "Obj");

/* lazily creates the display device, prepares the render target for this object and blits an entry */
GAME_FN(0x451e60, THISCALL, uint32_t, DuelEndEffect_Draw, (Obj *self, void *iface))
{
    uint32_t g = (uint32_t)Game_Instance;
    GfxRoot *root = (GfxRoot *)g;

    if (root->sub.device == 0) {
        uint32_t created = CALL(Surface_MakeNew);
        uint32_t sub_vt = root->sub.vtbl;
        CALL_THIS(((uint32_t *)sub_vt)[1], &root->sub);
        if (created != 0) {
            root->sub.device = created;
            root->sub.prev = (uint32_t)&root->sub;
            root->sub.next = (uint32_t)&root->sub;
        }
        uint32_t dev = root->sub.device;
        CALL_THIS(((uint32_t *)(*(uint32_t *)dev))[0x1a], (void *)dev, 800, 600, 0);
        uint32_t dev2 = root->sub.device;
        *(uint8_t *)(dev2 + 0x7a) = 1;
    }

    uint32_t dev = root->sub.device;
    CALL_THIS(((uint32_t *)(*(uint32_t *)iface))[3], iface, dev, 0, 0, 0, 0, 0);

    int32_t edi_val;
    int32_t v = (int32_t)self->field10;
    if (v < 0x80) {
        uint32_t idx = ((uint32_t)v - 0x80u) & 0x1ffu;
        edi_val = ((const int32_t *)0xa52ee8)[idx] >> 8;
    } else if (v <= 0x200) {
        edi_val = 0xff;
    } else if (v < 0x280) {
        uint32_t idx = (uint32_t)v & 0x1ffu;
        edi_val = ((const int32_t *)0xa52ee8)[idx] >> 8;
    } else {
        edi_val = 0;
        self->flag04 = 0;
    }

    uint32_t slot_addr = (uint32_t)((uint8_t *)guest_frame() + 0x14);
    *(uint32_t *)slot_addr = self->field18;

    uint32_t outobj = self->field6c;
    CALL_THIS(((uint32_t *)(*(uint32_t *)outobj))[0], (void *)outobj, slot_addr);

    uint32_t r = *(uint32_t *)slot_addr;
    CALL_THIS(((uint32_t *)self->inner_vtbl)[2], (uint8_t *)self + 0x1c, r, 0xffffffffu);

    r = *(uint32_t *)slot_addr;
    *(uint32_t *)(self->arr44 + r * 4) = 0;

    r = *(uint32_t *)slot_addr;
    uint32_t surf = *(uint32_t *)(self->arr7c + r * 8 + 4);
    return CALL_THIS(((uint32_t *)(*(uint32_t *)iface))[0x50 / 4], iface, surf, 400, 300, 0, (uint32_t)edi_val);
}
