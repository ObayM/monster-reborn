#include "../decomp.h"

static int32_t sar32_415840(int32_t x, unsigned n)
{
    unsigned s = n & 31u;
    uint32_t u = (uint32_t)x;
    uint32_t r;
    if (s == 0) return x;
    r = u >> s;
    if (x < 0) r |= ~(uint32_t)0 << (32u - s);
    return (int32_t)r;
}

/* updates layered map/display offsets and clears the finished state */
GAME_FN(0x415840, THISCALL, void, BustUpStart_Draw, (uint8_t *self, uint32_t arg2))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *g = (uint8_t *)(uint32_t)Game_Instance;
    uint8_t *thisp = self;
    uint8_t *p2 = (uint8_t *)arg2;
    int32_t baseOff;

    FIELD(uint32_t, frame, 0x1c) = (uint32_t)thisp;

    if (FIELD(uint32_t, g, 0x3b4) == 0) {
        uint32_t alloc = CALL(Surface_MakeNew);
        uint32_t vto = FIELD(uint32_t, g, 0x3b0);
        uint32_t fno = FIELD(uint32_t, (uint8_t *)vto, 4);
        CALL_THIS(fno, (void *)(g + 0x3b0));
        if (alloc != 0) {
            FIELD(uint32_t, g, 0x3b4) = alloc;
            FIELD(uint32_t, g, 0x3bc) = (uint32_t)(g + 0x3b0);
            FIELD(uint32_t, g, 0x3b8) = (uint32_t)(g + 0x3b0);
        }
        {
            uint8_t *o = (uint8_t *)FIELD(uint32_t, g, 0x3b4);
            uint32_t ovt = FIELD(uint32_t, o, 0);
            uint32_t of68 = FIELD(uint32_t, (uint8_t *)ovt, 0x68);
            CALL_THIS(of68, o, 0x320u, 0x258u, 0u);
        }
        {
            uint8_t *o2 = (uint8_t *)FIELD(uint32_t, g, 0x3b4);
            FIELD(uint8_t, o2, 0x7a) = 1;
        }
    }

    {
        uint32_t obj3b4 = FIELD(uint32_t, g, 0x3b4);
        uint32_t p2vt = FIELD(uint32_t, p2, 0);
        uint32_t p2fn = FIELD(uint32_t, (uint8_t *)p2vt, 0xc);
        CALL_THIS(p2fn, p2, obj3b4, 0u, 0u, 0u, 0u, 0u);
    }

    {
        uint32_t retObj = CALL(ImageList_Get, (void *)(thisp + 0x18), 2u);
        uint32_t rvt = FIELD(uint32_t, (uint8_t *)retObj, 0);
        uint32_t rfn = FIELD(uint32_t, (uint8_t *)rvt, 0x38);
        CALL_THIS(rfn, (void *)retObj,
                  (void *)(frame + 0x18), (void *)(frame + 0x20));
    }

    {
        uint8_t *p20 = (uint8_t *)FIELD(uint32_t, thisp, 0x20);
        int32_t v20 = (int32_t)FIELD(uint32_t, p20, 0x14);
        int32_t c = (int32_t)(FIELD(uint32_t, thisp, 0x14) - 0x40u);
        int32_t slot18;
        int32_t prod;
        int32_t prodSh;
        int32_t q20;
        int32_t rem20;

        if (c > 0x20) c = 0x20;
        FIELD(uint32_t, frame, 0x28) = (uint32_t)v20;

        slot18 = (int32_t)FIELD(uint32_t, frame, 0x18);
        prod = (int32_t)((uint32_t)c * (uint32_t)slot18);
        prodSh = sar32_415840(prod, 5);
        q20 = v20 / 1000;
        rem20 = v20 % 1000;
        baseOff = (int32_t)((uint32_t)q20 + (uint32_t)prodSh - (uint32_t)slot18);
        FIELD(uint32_t, frame, 0x14) = (uint32_t)rem20;
    }

    if ((int32_t)FIELD(uint32_t, thisp, 0x14) <= 0x80) {
        uint8_t *tr = (uint8_t *)FIELD(uint32_t, thisp, 0x68);
        uint32_t trvt;
        uint32_t trfn;
        uint32_t idx;
        uint8_t *emb;
        uint32_t evt;
        uint32_t efn;
        uint8_t *arr;
        uint32_t idx2;
        uint8_t *arr78;
        uint32_t p2vt;
        uint32_t p2fn;
        uint32_t arg1;
        uint32_t maintrem;

        FIELD(uint32_t, frame, 0x28) = 2u;
        trvt = FIELD(uint32_t, tr, 0);
        trfn = FIELD(uint32_t, (uint8_t *)trvt, 0);
        CALL_THIS(trfn, tr, (void *)(frame + 0x28));

        idx = FIELD(uint32_t, frame, 0x28);
        emb = thisp + 0x18;
        evt = FIELD(uint32_t, emb, 0);
        efn = FIELD(uint32_t, (uint8_t *)evt, 8);
        CALL_THIS(efn, emb, idx, 0xffffffffu);

        arr = (uint8_t *)FIELD(uint32_t, thisp, 0x40);
        idx2 = FIELD(uint32_t, frame, 0x28);
        FIELD(uint32_t, arr, idx2 * 4u) = 0;

        maintrem = FIELD(uint32_t, frame, 0x14);
        arr78 = (uint8_t *)FIELD(uint32_t, thisp, 0x78);
        p2vt = FIELD(uint32_t, p2, 0);
        idx2 = FIELD(uint32_t, frame, 0x28);
        arg1 = FIELD(uint32_t, arr78, idx2 * 8u + 4u);
        p2fn = FIELD(uint32_t, (uint8_t *)p2vt, 8);
        CALL_THIS(p2fn, p2, arg1, (uint32_t)baseOff, maintrem, 0u, 0u, 0u);
    }

    if ((int32_t)FIELD(uint32_t, thisp, 0x14) >= 0x80) {
        int32_t f14 = (int32_t)FIELD(uint32_t, thisp, 0x14);
        uint8_t *p20 = (uint8_t *)FIELD(uint32_t, thisp, 0x20);
        uint32_t idx0 = (uint32_t)(f14 != 0x80 ? 1 : 0) + 3u;
        uint32_t val = FIELD(uint32_t, p20, idx0 * 8u + 4u);

        FIELD(uint32_t, frame, 0x28) = val;
        if (val != 0) {
            uint8_t *tr = (uint8_t *)FIELD(uint32_t, thisp, 0x68);
            uint32_t trvt;
            uint32_t trfn;
            uint32_t idx1;
            uint8_t *emb;
            uint32_t evt;
            uint32_t efn;
            uint8_t *arr;
            uint32_t idx2;
            int32_t vi;
            int32_t qval;
            int32_t remval;
            uint32_t maintrem;
            uint32_t arg3;
            uint32_t arg2;
            uint8_t *arr78;
            uint32_t p2vt;
            uint32_t p2fn;
            uint32_t arg1;

            FIELD(uint32_t, frame, 0x10) = idx0;
            trvt = FIELD(uint32_t, tr, 0);
            trfn = FIELD(uint32_t, (uint8_t *)trvt, 0);
            CALL_THIS(trfn, tr, (void *)(frame + 0x10));

            idx1 = FIELD(uint32_t, frame, 0x10);
            emb = thisp + 0x18;
            evt = FIELD(uint32_t, emb, 0);
            efn = FIELD(uint32_t, (uint8_t *)evt, 8);
            CALL_THIS(efn, emb, idx1, 0xffffffffu);

            arr = (uint8_t *)FIELD(uint32_t, thisp, 0x40);
            idx2 = FIELD(uint32_t, frame, 0x10);
            FIELD(uint32_t, arr, idx2 * 4u) = 0;

            vi = (int32_t)FIELD(uint32_t, frame, 0x28);
            qval = vi / 1000;
            remval = vi % 1000;
            maintrem = FIELD(uint32_t, frame, 0x14);
            arg3 = (uint32_t)remval + maintrem;

            arr78 = (uint8_t *)FIELD(uint32_t, thisp, 0x78);
            p2vt = FIELD(uint32_t, p2, 0);
            arg2 = (uint32_t)qval + (uint32_t)baseOff;
            idx2 = FIELD(uint32_t, frame, 0x10);
            arg1 = FIELD(uint32_t, arr78, idx2 * 8u + 4u);
            p2fn = FIELD(uint32_t, (uint8_t *)p2vt, 8);
            CALL_THIS(p2fn, p2, arg1, arg2, arg3, 0u, 0u, 0u);
        }
    }

    {
        int32_t f14 = (int32_t)FIELD(uint32_t, thisp, 0x14);
        int32_t rounded = (int32_t)((uint32_t)f14 + (f14 < 0 ? 7u : 0u));
        uint32_t sel = (uint32_t)sar32_415840(rounded, 3) & 3u;

        if (sel != 0 && f14 < 0x10000) {
            uint32_t tableIdx = FIELD(uint32_t, (uint8_t *)ADDR(BustUpStart_FrameTable), sel * 4u);
            uint8_t *p20 = (uint8_t *)FIELD(uint32_t, thisp, 0x20);
            uint32_t val;
            uint8_t *tr;
            uint32_t trvt;
            uint32_t trfn;
            uint32_t idx1;
            uint8_t *emb;
            uint32_t evt;
            uint32_t efn;
            uint8_t *arr;
            uint32_t idx2;
            int32_t vi;
            int32_t remval;
            uint32_t maintrem;
            uint32_t arg3;
            uint32_t p2vt;
            int32_t qval;
            uint32_t arg2;
            uint8_t *arr78;
            uint32_t arg1;
            uint32_t p2vtStored;
            uint32_t p2fn;

            FIELD(uint32_t, frame, 0x10) = tableIdx;
            val = FIELD(uint32_t, p20, tableIdx * 8u + 4u);
            tr = (uint8_t *)FIELD(uint32_t, thisp, 0x68);
            FIELD(uint32_t, frame, 0x28) = val;

            trvt = FIELD(uint32_t, tr, 0);
            trfn = FIELD(uint32_t, (uint8_t *)trvt, 0);
            CALL_THIS(trfn, tr, (void *)(frame + 0x10));

            idx1 = FIELD(uint32_t, frame, 0x10);
            emb = thisp + 0x18;
            evt = FIELD(uint32_t, emb, 0);
            efn = FIELD(uint32_t, (uint8_t *)evt, 8);
            CALL_THIS(efn, emb, idx1, 0xffffffffu);

            arr = (uint8_t *)FIELD(uint32_t, thisp, 0x40);
            idx2 = FIELD(uint32_t, frame, 0x10);
            FIELD(uint32_t, arr, idx2 * 4u) = 0;

            vi = (int32_t)val;
            remval = vi % 1000;
            maintrem = FIELD(uint32_t, frame, 0x14);
            arg3 = (uint32_t)remval + maintrem;

            p2vt = FIELD(uint32_t, p2, 0);
            qval = (int32_t)FIELD(uint32_t, frame, 0x28) / 1000;
            FIELD(uint32_t, frame, 0x28) = p2vt;
            arg2 = (uint32_t)qval + (uint32_t)baseOff;

            idx2 = FIELD(uint32_t, frame, 0x10);
            arr78 = (uint8_t *)FIELD(uint32_t, thisp, 0x78);
            arg1 = FIELD(uint32_t, arr78, idx2 * 8u + 4u);
            p2vtStored = FIELD(uint32_t, frame, 0x28);
            p2fn = FIELD(uint32_t, (uint8_t *)p2vtStored, 8);
            CALL_THIS(p2fn, p2, arg1, arg2, arg3, 0u, 0u, 0u);
        }
    }

    if ((int32_t)FIELD(uint32_t, thisp, 0x14) >= 0x10100) {
        uint32_t gp;
        FIELD(uint8_t, thisp, 4) = 0;
        gp = DuelTransition_Instance;
        if (gp != 0) {
            FIELD(uint8_t, (uint8_t *)gp, 5) = 0;
        }
    }
}
