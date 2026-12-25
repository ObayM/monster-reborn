#include "../decomp.h"

/* initializes a UI panel: fills a local RECT, issues a sequence of virtual text/state calls, then fills two parallel entry tables */
GAME_FN(0x46ddb0, THISCALL, uint32_t, TrunkPanel_Draw, (uint8_t *self, uint32_t param2))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t edi_obj = (uint32_t)(uintptr_t)(self + 0x11c);
    uint32_t *vt;
    uint32_t g;
    uint32_t v;

    g = *(volatile uint32_t *)(uintptr_t)ADDR(TrunkPanel_SlideX);
    *(volatile uint32_t *)(frame + 0x18) = (uint32_t)(0xbdu - g);
    *(volatile uint32_t *)(frame + 0x10) = 0u;
    *(volatile uint32_t *)(frame + 0x14) = 0u;
    *(volatile uint32_t *)(frame + 0x1c) = 0x258u;

    vt = *(uint32_t **)(uintptr_t)param2;
    v = CALL(ImageList_Get, (void *)(uintptr_t)edi_obj, 6u);
    CALL_THIS(vt[3], (void *)(uintptr_t)param2, v, 0x247u, 0u, 0u, 0u, 0u);

    vt = *(uint32_t **)(uintptr_t)param2;
    v = CALL(ImageList_Get, (void *)(uintptr_t)edi_obj, 7u);
    CALL_THIS(vt[3], (void *)(uintptr_t)param2, v, 0x247u, 0x255u, 0u, 0u, 0u);

    vt = *(uint32_t **)(uintptr_t)param2;
    g = *(volatile uint32_t *)(uintptr_t)ADDR(TrunkPanel_SlideX);
    CALL_THIS(vt[2], (void *)(uintptr_t)param2,
              (uint32_t)(uintptr_t)(self + 0x1a8),
              g + 0x2a8u,
              0u,
              (uint32_t)(uintptr_t)(frame + 0x10),
              0u, 0u);

    {
        int32_t x = (int32_t)(*(uint32_t *)(self + 0x104) - 0x80u);
        uint32_t m = (x > 0) ? (uint32_t)x : 0u;
        int32_t t = (int32_t)(m * 0x27u);
        t = (t + ((t >> 31) & 0x7f)) >> 7;
        t -= 0x27;
        vt = *(uint32_t **)(uintptr_t)param2;
        v = CALL(ImageList_Get, (void *)(uintptr_t)edi_obj, 2u);
        CALL_THIS(vt[2], (void *)(uintptr_t)param2, v, 0x26cu, (uint32_t)t, 0u, 0u, 0u);
    }

    *(volatile uint32_t *)(frame + 0x24) = 1u;

    {
        uint32_t obj = *(uint32_t *)(self + 0x16c);
        uint32_t *ovt = *(uint32_t **)(uintptr_t)obj;
        CALL_THIS(ovt[0], (void *)(uintptr_t)obj, (uint32_t)(uintptr_t)(frame + 0x24));
    }
    {
        uint32_t idx = *(volatile uint32_t *)(frame + 0x24);
        uint32_t *evt = *(uint32_t **)(uintptr_t)(self + 0x11c);
        CALL_THIS(evt[2], (void *)(uintptr_t)(self + 0x11c), idx, 0xffffffffu);
    }
    {
        uint32_t idx = *(volatile uint32_t *)(frame + 0x24);
        uint32_t arr = *(uint32_t *)(self + 0x144);
        *(volatile uint32_t *)(uintptr_t)(arr + idx * 4u) = 0u;
    }
    {
        uint32_t idx = *(volatile uint32_t *)(frame + 0x24);
        uint32_t tbl = *(uint32_t *)(self + 0x17c);
        uint32_t val = *(uint32_t *)(uintptr_t)(tbl + idx * 8u + 4u);
        uint32_t *pvt = *(uint32_t **)(uintptr_t)param2;
        CALL_THIS(pvt[2], (void *)(uintptr_t)param2, val, 0x2ffu, 0u, 0u, 0u, 0u);
    }
    {
        uint32_t *svt = *(uint32_t **)(uintptr_t)(self + 0x10);
        CALL_THIS(svt[5], (void *)(uintptr_t)(self + 0x10), param2);
    }

    {
        uint32_t i = 0;
        uint32_t off = 0;
        uint32_t p = (uint32_t)(uintptr_t)self + 0x3d8cu;
        for (;;) {
            uint32_t st = *(uint32_t *)(self + 0x228);
            uint32_t base = *(uint32_t *)(uintptr_t)(st + 0xe4u);
            int32_t count;
            if (base != 0u) {
                uint32_t sz = (*(uint32_t *)(uintptr_t)(st + 0xe8u) - base) & 0xfffffff0u;
                if ((int32_t)sz > 0xa0)
                    count = 10;
                else
                    count = (int32_t)(*(uint32_t *)(uintptr_t)(st + 0xe8u) - base) >> 4;
            } else {
                count = 0;
            }
            if ((int32_t)i >= count) break;
            {
                uint32_t d1 = *(volatile uint32_t *)(uintptr_t)0x5db694;
                uint32_t d2 = *(volatile uint32_t *)(uintptr_t)0x5db690;
                uint32_t gg = *(volatile uint32_t *)(uintptr_t)ADDR(TrunkPanel_SlideX);
                uint32_t va, vb;
                i++;
                *(volatile uint32_t *)(uintptr_t)p = off + d1 + 0x23u;
                *(volatile uint32_t *)(uintptr_t)(p - 4u) = d2 + gg + 0xfu;
                d1 = *(volatile uint32_t *)(uintptr_t)0x5db694;
                d2 = *(volatile uint32_t *)(uintptr_t)0x5db690;
                gg = *(volatile uint32_t *)(uintptr_t)ADDR(TrunkPanel_SlideX);
                va = off + d1 - 2u;
                off += 0x37u;
                vb = d2 + gg - 1u;
                *(volatile uint32_t *)(uintptr_t)(p + 0x870u) = va;
                *(volatile uint32_t *)(uintptr_t)(p + 0x86cu) = vb;
                p += 0xd8u;
            }
        }
        return p;
    }
}
