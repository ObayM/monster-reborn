#include "../decomp.h"

#define P32_489170(x) ((uint32_t)(uintptr_t)(x))
#define VT_489170(o, off) (*(uint32_t *)((uintptr_t)*(uint32_t *)(o) + (uintptr_t)(off)))

static void SelectSlot_489170(uint8_t *esi, uint8_t *slotp) {
    uint8_t *mgr = (uint8_t *)(uintptr_t)FIELD(uint32_t, esi, 0x50);
    uint32_t slot;
    uint32_t *arr;

    CALL_THIS(VT_489170(mgr, 0), mgr, P32_489170(slotp));
    slot = *(uint32_t *)slotp;
    CALL_THIS(VT_489170(esi, 8), esi, slot, 0xffffffffu);
    arr = (uint32_t *)(uintptr_t)FIELD(uint32_t, esi, 0x28);
    arr[slot] = 0;
}

static int32_t Sar8_489170(uint32_t x) {
    if (x & 0x80000000u) {
        return (int32_t)((x >> 8) | 0xff000000u);
    }
    return (int32_t)(x >> 8);
}

/* updates the transition sprites/slots for an object, driven by the phase value */
GAME_FN(0x489170, THISCALL, void, sub_489170_489170, (uint8_t *self, uint8_t *obj, int32_t val)) {
    uint8_t *fr = (uint8_t *)guest_frame();
    uint8_t *esi = self + 0x24;
    uint32_t *objvt = *(uint32_t **)obj;
    uint32_t idx;
    int32_t v;

    FIELD(uint32_t, fr, 0x28) = P32_489170(self);

    idx = CALL_THIS(0x417f40, esi, 5u);
    CALL_THIS(objvt[3], obj, idx, 0u, 0u, 0u, 0u, 0u);

    v = (int32_t)FIELD(uint32_t, fr, 0x44);
    if (v >= 0x80) {
        uint32_t base;
        int32_t tm;
        int32_t q;
        int32_t r;
        uint32_t cu;
        int32_t c;
        uint32_t slot;
        uint32_t chosen;
        uint32_t sprites_addr;
        uint8_t *sprites;
        uint8_t *spr;

        FIELD(uint32_t, fr, 0x44) = 0x100u;
        base = FIELD(uint32_t, self, 0x2c);
        tm = *(int32_t *)((uint8_t *)(uintptr_t)base + 0x34);
        q = tm / 1000;
        FIELD(uint32_t, fr, 0x30) = (uint32_t)q;
        r = tm % 1000;

        cu = ((uint32_t)v) * 4u - 0x200u;
        c = (int32_t)cu;
        if (!(c > 0x100)) {
            FIELD(uint32_t, fr, 0x44) = (uint32_t)c;
        }

        FIELD(uint32_t, fr, 0x40) = 6u;
        SelectSlot_489170(esi, fr + 0x40);

        chosen = FIELD(uint32_t, fr, 0x44);
        slot = FIELD(uint32_t, fr, 0x40);
        sprites_addr = FIELD(uint32_t, esi, 0x60);
        sprites = (uint8_t *)(uintptr_t)sprites_addr;
        spr = (uint8_t *)(uintptr_t)*(uint32_t *)(sprites + slot * 8u + 4u);

        CALL_THIS(VT_489170(obj, 0x48), obj, spr, FIELD(uint32_t, fr, 0x30),
                  (uint32_t)r, chosen, 0u, 0u, 0u);

        if (FIELD(int32_t, self, 0x10) == 1 && FIELD(int32_t, self, 0x18) == 0xc0) {
            FIELD(int32_t, self, 0x18) = 0x100;
        }
        return;
    }

    {
        uint32_t b;
        uint32_t a1;
        uint32_t a2;
        uint8_t *selfp;

        b = 0x16u;
        a1 = (uint32_t)v + (uint32_t)v;
        FIELD(uint32_t, fr, 0x1c) = a1;
        FIELD(uint32_t, fr, 0x14) = 0xa8u;
        a2 = (0x80u - (uint32_t)v) << 1;
        FIELD(uint32_t, fr, 0x18) = a2;
        selfp = self;

        do {
            uint32_t slot;
            uint32_t slot2;
            uint32_t slot3;
            uint32_t slot4;
            uint32_t sprites_addr;
            uint8_t *sprites;
            uint8_t *spr1;
            uint8_t *spr2;
            uint8_t *spr3;
            uint8_t *spr4;
            uint8_t *base;
            uint8_t *objcur;
            uint32_t xv;
            int32_t timev;
            int32_t q;
            int32_t rem;
            uint32_t m;
            uint32_t adj;
            uint32_t sumu;
            int32_t blend;

            FIELD(uint32_t, fr, 0x44) = b - 1u;
            SelectSlot_489170(esi, fr + 0x44);

            slot = FIELD(uint32_t, fr, 0x44);
            sprites_addr = FIELD(uint32_t, esi, 0x60);
            sprites = (uint8_t *)(uintptr_t)sprites_addr;
            spr1 = (uint8_t *)(uintptr_t)*(uint32_t *)(sprites + slot * 8u + 4u);
            FIELD(uint8_t, spr1, 0x7a) = 1;
            CALL_THIS(VT_489170(spr1, 0x38), spr1,
                      P32_489170(fr + 0x20), P32_489170(fr + 0x34));

            base = (uint8_t *)(uintptr_t)FIELD(uint32_t, selfp, 0x2c);
            xv = FIELD(uint32_t, fr, 0x14);
            FIELD(uint32_t, fr, 0x20) = 0x136u;
            timev = *(int32_t *)(base + xv + 0x0cu);
            FIELD(uint32_t, fr, 0x10) = b;
            FIELD(uint32_t, fr, 0x30) = (uint32_t)timev;
            SelectSlot_489170(esi, fr + 0x10);

            slot2 = FIELD(uint32_t, fr, 0x10);
            sprites_addr = FIELD(uint32_t, esi, 0x60);
            sprites = (uint8_t *)(uintptr_t)sprites_addr;
            spr2 = (uint8_t *)(uintptr_t)*(uint32_t *)(sprites + slot2 * 8u + 4u);
            CALL_THIS(VT_489170(spr2, 0x38), spr2,
                      P32_489170(fr + 0x2c), P32_489170(fr + 0x38));

            FIELD(uint32_t, fr, 0x2c) = 0x230u;
            q = timev / 1000;
            m = ((uint32_t)q - FIELD(uint32_t, fr, 0x20)) * FIELD(uint32_t, fr, 0x1c)
              + ((uint32_t)q + 0x230u) * FIELD(uint32_t, fr, 0x18);
            adj = (m & 0x80000000u) ? 0xffu : 0u;
            sumu = m + adj;
            blend = Sar8_489170(sumu);
            FIELD(uint32_t, fr, 0x24) = (uint32_t)blend;
            CALL_THIS(0x4b1160, spr1, 0u);

            FIELD(uint32_t, fr, 0x10) = b;
            SelectSlot_489170(esi, fr + 0x10);

            slot3 = FIELD(uint32_t, fr, 0x10);
            sprites_addr = FIELD(uint32_t, esi, 0x60);
            sprites = (uint8_t *)(uintptr_t)sprites_addr;
            spr3 = (uint8_t *)(uintptr_t)*(uint32_t *)(sprites + slot3 * 8u + 4u);
            CALL_THIS(0x4ad9c0, spr1, spr3, (uint32_t)(q - blend),
                      0u, 0u, 0u, 0u);

            FIELD(uint32_t, fr, 0x10) = b + 1u;
            SelectSlot_489170(esi, fr + 0x10);

            slot4 = FIELD(uint32_t, fr, 0x10);
            sprites_addr = FIELD(uint32_t, esi, 0x60);
            sprites = (uint8_t *)(uintptr_t)sprites_addr;
            spr4 = (uint8_t *)(uintptr_t)*(uint32_t *)(sprites + slot4 * 8u + 4u);
            CALL_THIS(VT_489170(spr1, 0x94), spr1, spr4,
                      0u, 0xffu, 0u, 0xffu, 0u);

            objcur = (uint8_t *)(uintptr_t)FIELD(uint32_t, fr, 0x40);
            rem = (int32_t)FIELD(uint32_t, fr, 0x30) % 1000;
            CALL_THIS(VT_489170(objcur, 0x9c), objcur, spr1,
                      FIELD(uint32_t, fr, 0x24), (uint32_t)rem, 0u, 0u, 0u);

            FIELD(uint32_t, fr, 0x14) = FIELD(uint32_t, fr, 0x14) + 0x18u;
            FIELD(uint32_t, fr, 0x18) = FIELD(uint32_t, fr, 0x18) - 0x10u;
            FIELD(uint32_t, fr, 0x1c) = FIELD(uint32_t, fr, 0x1c) + 0x10u;
            b += 3u;
        } while ((int32_t)FIELD(uint32_t, fr, 0x14) < 0xd8);
    }
}
