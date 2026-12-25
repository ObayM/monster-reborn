#include "../decomp.h"

static uint32_t GetVfn_449850(uint8_t *obj, uint32_t off)
{
    uint32_t vt = *(uint32_t *)obj;
    return *(uint32_t *)(uintptr_t)(vt + off);
}

/* updates a collection of timed slots, redraws their sprites, and advances their state */
GAME_FN(0x449850, THISCALL, uint32_t, FieldView_Draw, (uint8_t *self, uint8_t *arg))
{
    uint8_t *fr = (uint8_t *)guest_frame();
    uint32_t state = FIELD(uint32_t, self, 0x10);

    if (state == 0u) {
        uint32_t idx;
        uint8_t *allocA;
        uint8_t *objA;
        uint8_t *arr;
        uint32_t argfn;
        uint32_t sprite;

        FIELD(uint32_t, fr, 0x10) = FIELD(uint32_t, self, 0x18) * 2u + 2u;
        allocA = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
        CALL_THIS(GetVfn_449850(allocA, 0), allocA, fr + 0x10);

        idx = FIELD(uint32_t, fr, 0x10);
        objA = self + 0x28;
        CALL_THIS(GetVfn_449850(objA, 8), objA, idx, 0xffffffffu);

        arr = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x50);
        FIELD(uint32_t, arr, idx * 4u) = 0u;

        argfn = GetVfn_449850(arg, 0xc);
        arr = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x88);
        sprite = FIELD(uint32_t, arr, idx * 8u + 4u);
        CALL_THIS(argfn, arg, sprite, 0xe6u, 0u, 0u, 0u, 0u);
    } else if ((int32_t)state >= 0x180) {
        uint8_t *objA = self + 0x28;
        uint8_t *dest = self + 0x15c;
        uint8_t *allocA;
        uint8_t *arr;
        uint32_t val;
        uint32_t nextv;
        uint32_t idx;
        uint32_t argfn;
        uint32_t sprite;

        val = FIELD(uint32_t, self, 0x18) * 2u + 2u;
        CALL_THIS(GetVfn_449850(objA, 0xc), objA, val);
        CALL_THIS(GetVfn_449850(dest, 4), dest);

        FIELD(uint32_t, self, 0x10) = 0u;
        nextv = FIELD(uint32_t, self, 0x1c);
        FIELD(uint32_t, self, 0x18) = nextv;

        FIELD(uint32_t, fr, 0x10) = nextv * 2u + 2u;
        allocA = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
        CALL_THIS(GetVfn_449850(allocA, 0), allocA, fr + 0x10);

        idx = FIELD(uint32_t, fr, 0x10);
        CALL_THIS(GetVfn_449850(objA, 8), objA, idx, 0xffffffffu);

        arr = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x50);
        FIELD(uint32_t, arr, idx * 4u) = 0u;

        argfn = GetVfn_449850(arg, 0xc);
        arr = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x88);
        sprite = FIELD(uint32_t, arr, idx * 8u + 4u);
        CALL_THIS(argfn, arg, sprite, 0xe6u, 0u, 0u, 0u, 0u);
    } else {
        uint8_t *objA = self + 0x28;

        if (FIELD(uint32_t, self, 0x160) == 0u) {
            uint32_t idx;
            uint8_t *allocA;
            uint8_t *arr;
            uint32_t src;
            uint32_t open_addr;
            uint8_t *open;
            uint8_t *dest;

            FIELD(uint32_t, fr, 0x10) = FIELD(uint32_t, self, 0x18) * 2u + 2u;
            allocA = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
            CALL_THIS(GetVfn_449850(allocA, 0), allocA, fr + 0x10);

            idx = FIELD(uint32_t, fr, 0x10);
            CALL_THIS(GetVfn_449850(objA, 8), objA, idx, 0xffffffffu);

            arr = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x50);
            FIELD(uint32_t, arr, idx * 4u) = 0u;

            arr = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x88);
            src = FIELD(uint32_t, arr, idx * 8u + 4u);
            open_addr = CALL(Surface_CopyShared, src, fr + 0x1c);
            open = (uint8_t *)(uintptr_t)open_addr;
            dest = self + 0x15c;

            if (dest != open) {
                CALL_THIS(GetVfn_449850(dest, 4), dest);

                if (FIELD(uint32_t, open, 8) != 0u) {
                    uint32_t prev;
                    uint32_t prev2;
                    uint8_t *prevp;

                    FIELD(uint32_t, dest, 8) = open_addr;
                    prev = FIELD(uint32_t, open, 0xc);
                    FIELD(uint32_t, dest, 0xc) = prev;
                    prev2 = FIELD(uint32_t, open, 0xc);
                    prevp = (uint8_t *)(uintptr_t)prev2;
                    FIELD(uint32_t, prevp, 8) = (uint32_t)(uintptr_t)dest;
                    FIELD(uint32_t, open, 0xc) = (uint32_t)(uintptr_t)dest;
                }

                FIELD(uint32_t, dest, 4) = FIELD(uint32_t, open, 4);
            }

            FIELD(uint32_t, fr, 0x1c) = ADDR(SharedRef_LayerVtable);
            CALL(SharedRef_Release, fr + 0x1c);
        }

        {
            uint32_t idx;
            uint8_t *allocA;
            uint8_t *arr;
            uint32_t sprite;
            uint32_t prod_bits;
            int32_t prod;
            int32_t q;
            int32_t q2;
            uint64_t r1;
            uint64_t r2;
            uint32_t obj160;
            uint32_t argfn;

            FIELD(uint32_t, fr, 0x10) = FIELD(uint32_t, self, 0x1c) * 2u + 2u;
            allocA = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x78);
            CALL_THIS(GetVfn_449850(allocA, 0), allocA, fr + 0x10);

            idx = FIELD(uint32_t, fr, 0x10);
            CALL_THIS(GetVfn_449850(objA, 8), objA, idx, 0xffffffffu);

            arr = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x50);
            FIELD(uint32_t, arr, idx * 4u) = 0u;

            arr = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x88);
            sprite = FIELD(uint32_t, arr, idx * 8u + 4u);

            prod_bits = FIELD(uint32_t, self, 0x10);
            prod = (int32_t)(prod_bits * 0x24u);
            q = prod / 0x180;

            r1 = CALL64(FieldView_GetMarkPos, (uint32_t)q);
            q2 = (int32_t)((uint32_t)q - 1u);
            FIELD(uint32_t, fr, 0x1c) = (uint32_t)r1;
            FIELD(uint32_t, fr, 0x20) = (uint32_t)(r1 >> 32);

            r2 = CALL64(FieldView_GetMarkPos, (uint32_t)q2);
            FIELD(uint32_t, fr, 0x14) = (uint32_t)(r2 >> 32);
            FIELD(uint32_t, fr, 0x10) = (uint32_t)r2;

            CALL(Surface_DrawThickLine, FIELD(uint32_t, self, 0x160), sprite, fr + 0x10, fr + 0x1c, 0x40);

            obj160 = FIELD(uint32_t, self, 0x160);
            argfn = GetVfn_449850(arg, 0xc);
            CALL_THIS(argfn, arg, obj160, 0xe6u, 0u, 0u, 0u, 0u);
        }
    }

    FIELD(uint32_t, fr, 0x10) = 0u;
    FIELD(uint32_t, fr, 0x18) = 0u;

    for (;;) {
        uint32_t shift = FIELD(uint32_t, fr, 0x18);
        uint32_t counter = FIELD(uint32_t, fr, 0x10);
        uint32_t bits = (FIELD(uint32_t, self, 0x24) >> (shift & 31u)) & 7u;

        if (bits != 0u) {
            int32_t ci = (int32_t)counter;
            int32_t q5 = ci / 5;
            int32_t rem = ci % 5;
            uint64_t r;
            uint8_t *allocB;
            uint32_t idx2;
            uint8_t *objB;
            uint8_t *arr;
            uint32_t argfn;
            uint32_t sprite;
            uint32_t low;
            uint32_t high;
            uint32_t old;
            uint32_t sh2;
            uint32_t mask;
            uint32_t inc;

            r = CALL64(Place_GetFirstCardPos, (uint32_t)q5, rem);
            FIELD(uint32_t, fr, 0x1c) = (uint32_t)r;
            FIELD(uint32_t, fr, 0x20) = (uint32_t)(r >> 32);

            FIELD(uint32_t, fr, 0x3c) = bits / 2u;
            allocB = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x104);
            CALL_THIS(GetVfn_449850(allocB, 0), allocB, fr + 0x3c);

            idx2 = FIELD(uint32_t, fr, 0x3c);
            objB = self + 0xb4;
            CALL_THIS(GetVfn_449850(objB, 8), objB, idx2, 0xffffffffu);

            arr = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0xdc);
            FIELD(uint32_t, arr, idx2 * 4u) = 0u;

            argfn = GetVfn_449850(arg, 0x50);
            arr = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x114);
            sprite = FIELD(uint32_t, arr, idx2 * 8u + 4u);
            low = FIELD(uint32_t, fr, 0x1c);
            high = FIELD(uint32_t, fr, 0x20);

            CALL_THIS(argfn, arg, sprite, low, high, 0u, 0x100u);

            old = FIELD(uint32_t, self, 0x24);
            sh2 = FIELD(uint32_t, fr, 0x18);
            mask = 7u << (sh2 & 31u);
            inc = (bits < 7u) ? 1u : 0u;
            FIELD(uint32_t, self, 0x24) =
                ((bits + inc) << (sh2 & 31u)) | (old & ~mask);
        }

        {
            uint32_t newshift = FIELD(uint32_t, fr, 0x18) + 3u;
            uint32_t newcounter = FIELD(uint32_t, fr, 0x10) + 1u;
            FIELD(uint32_t, fr, 0x10) = newcounter;
            FIELD(uint32_t, fr, 0x18) = newshift;
            if ((int32_t)newshift >= 0x1e) {
                break;
            }
        }
    }

    {
        uint32_t f20 = FIELD(uint32_t, self, 0x20);

        if ((int32_t)f20 < 0) {
            FIELD(uint32_t, self, 0x20) = 0xffffffffu;
            return f20;
        }

        {
            uint32_t side = f20 & 0xffu;
            uint32_t zone = FIELD(uint8_t, self, 0x21);
            uint64_t r;
            int32_t g;
            uint32_t ebx;
            uint8_t *allocB;
            uint32_t idx;
            uint8_t *objB;
            uint8_t *arr;
            uint32_t low;
            uint32_t high;
            uint32_t sprite;
            uint32_t retval;

            r = CALL64(Place_GetFirstCardPos, side, zone);
            FIELD(uint32_t, fr, 0x14) = (uint32_t)(r >> 32);
            FIELD(uint32_t, fr, 0x10) = (uint32_t)r;

            g = GAME_VAR(int32_t, ADDR(Game_FrameCount));
            ebx = (0u - (uint32_t)g) << 2;

            FIELD(uint32_t, fr, 0x3c) = 5u;
            allocB = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x104);
            CALL_THIS(GetVfn_449850(allocB, 0), allocB, fr + 0x3c);

            idx = FIELD(uint32_t, fr, 0x3c);
            objB = self + 0xb4;
            CALL_THIS(GetVfn_449850(objB, 8), objB, idx, 0xffffffffu);

            arr = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0xdc);
            FIELD(uint32_t, arr, idx * 4u) = 0u;

            low = FIELD(uint32_t, fr, 0x10);
            high = FIELD(uint32_t, fr, 0x14);
            arr = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x114);
            sprite = FIELD(uint32_t, arr, idx * 8u + 4u);

            CALL(Sprite_DrawRotScaled, arg, sprite, low, high, ebx, 0x10000u, 0x10000u, 0u);

            allocB = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x104);
            FIELD(uint32_t, fr, 0x18) = 4u;
            CALL_THIS(GetVfn_449850(allocB, 0), allocB, fr + 0x18);

            idx = FIELD(uint32_t, fr, 0x18);
            CALL_THIS(GetVfn_449850(objB, 8), objB, idx, 0xffffffffu);

            arr = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0xdc);
            FIELD(uint32_t, arr, idx * 4u) = 0u;

            low = FIELD(uint32_t, fr, 0x10);
            high = FIELD(uint32_t, fr, 0x14);
            arr = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x114);
            sprite = FIELD(uint32_t, arr, idx * 8u + 4u);

            retval = CALL(Sprite_DrawRotScaled, arg, sprite, low, high,
                                ebx + ebx, 0x10000u, 0x10000u, 0u);

            FIELD(uint32_t, self, 0x20) = 0xffffffffu;
            return retval;
        }
    }
}
