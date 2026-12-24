#include "../decomp.h"

static uint32_t gf_r32(uint32_t off) {
    return *(volatile uint32_t *)((uint8_t *)guest_frame() + off);
}

static void gf_w32(uint32_t off, uint32_t val) {
    *(volatile uint32_t *)((uint8_t *)guest_frame() + off) = val;
}

static uint32_t gf_addr(uint32_t off) {
    return (uint32_t)(uintptr_t)((uint8_t *)guest_frame() + off);
}

/* splits/tiles a draw operation across a range using virtual callbacks */
GAME_FN(0x558880, CDECLCALL, uint32_t, sub_558880,
        (uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5,
         uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9, uint32_t a10)) {
    int32_t cnt = (int32_t)a5;

    if (cnt <= 0) {
        return 0;
    }

    if (cnt >= 0x100 && a7 <= 3u) {
        uint32_t vt = *(volatile uint32_t *)a2;
        uint32_t fn;

        switch (a7) {
        case 0:
            fn = *(uint32_t *)(vt + 0x0c);
            return CALL_THIS(fn, a2, a1, a3, a4, 0, 0, a10);
        case 1:
            fn = *(uint32_t *)(vt + 0x08);
            return CALL_THIS(fn, a2, a1, a3, a4, 0, 0, a10);
        case 2:
            fn = *(uint32_t *)(vt + 0x20);
            return CALL_THIS(fn, a2, a1, a3, a4, a8, 0, 0, a10);
        default:
            fn = *(uint32_t *)(vt + 0x4c);
            return CALL_THIS(fn, a2, a1, a3, a4, 0, 0, a10);
        }
    }

    uint32_t origA1 = a1;
    uint32_t vtA1 = *(volatile uint32_t *)origA1;
    uint32_t fn0 = *(uint32_t *)(vtA1 + 0x38);
    CALL_THIS(fn0, origA1, gf_addr(0x10), gf_addr(0x30));

    uint32_t a9v = gf_r32(0x50);
    uint32_t wraw = gf_r32(0x30);

    gf_w32(0x1c, 0);
    gf_w32(0x08, 0);

    uint32_t num = wraw + a9v + 1u;
    int32_t n = (int32_t)num / (int32_t)a9v;
    gf_w32(0x18, (uint32_t)n);

    uint32_t t = ((uint32_t)n + a9v) * (uint32_t)cnt;
    uint32_t t2 = t + ((t & 0x80000000u) ? 0xffu : 0u);
    uint32_t out0 = gf_r32(0x10);
    uint32_t totalBits = t2 >> 8;
    if (t2 & 0x80000000u) {
        totalBits |= 0xFF000000u;
    }

    gf_w32(0x14, totalBits);
    gf_w32(0x24, out0);

    if (n <= 0) {
        return 0;
    }

    uint32_t a4v = gf_r32(0x3c);
    uint32_t a2v = gf_r32(0x34);
    gf_w32(0x40, 0);
    uint32_t a10v = gf_r32(0x54);
    gf_w32(0x0c, totalBits);

    for (;;) {
        uint32_t totalNow = gf_r32(0x14);
        uint32_t iNow = gf_r32(0x08);

        if ((int32_t)iNow >= (int32_t)totalNow) {
            break;
        }

        uint32_t a9now = gf_r32(0x50);
        uint32_t remaining = gf_r32(0x0c);
        uint32_t chunk = remaining;
        if ((int32_t)chunk > (int32_t)a9now) {
            chunk = a9now;
        }

        uint8_t mirror = (uint8_t)gf_r32(0x44);
        uint32_t pos = gf_r32(0x40);

        gf_w32(0x20, pos);
        uint32_t start;
        uint32_t end;

        if (mirror != 0) {
            start = pos;
            end = pos + chunk;
            gf_w32(0x28, end);
        } else {
            uint32_t wv = gf_r32(0x30);
            uint32_t e = wv - pos;
            end = e;
            gf_w32(0x28, e);
            start = e - chunk;
            gf_w32(0x20, start);
        }

        int32_t W = (int32_t)gf_r32(0x30);
        if ((int32_t)end > W) {
            end = (uint32_t)W - 1u;
            gf_w32(0x28, end);
        }

        if ((int32_t)start < 0) {
            start = 0;
            gf_w32(0x20, start);
        }

        uint32_t sel = gf_r32(0x48);
        if (sel <= 3u) {
            uint32_t coord = start + a4v;
            uint32_t a3v = gf_r32(0x38);
            uint32_t sptr = gf_addr(0x1c);
            uint32_t vtB = *(volatile uint32_t *)a2v;
            uint32_t fn;

            switch (sel) {
            case 0:
                fn = *(uint32_t *)(vtB + 0x0c);
                CALL_THIS(fn, a2v, origA1, a3v, coord, sptr, 0, a10v);
                break;
            case 1:
                fn = *(uint32_t *)(vtB + 0x08);
                CALL_THIS(fn, a2v, origA1, a3v, coord, sptr, 0, a10v);
                break;
            case 2: {
                uint32_t a8v = gf_r32(0x4c);
                fn = *(uint32_t *)(vtB + 0x20);
                CALL_THIS(fn, a2v, origA1, a3v, coord, a8v, sptr, 0, a10v);
                break;
            }
            default:
                fn = *(uint32_t *)(vtB + 0x4c);
                CALL_THIS(fn, a2v, origA1, a3v, coord, sptr, 0, a10v);
                break;
            }
        }

        uint32_t i2 = gf_r32(0x08);
        uint32_t rem2 = gf_r32(0x0c);
        uint32_t pos2 = gf_r32(0x40);

        i2++;
        rem2--;

        gf_w32(0x08, i2);
        gf_w32(0x0c, rem2);

        uint32_t step = gf_r32(0x50);
        uint32_t n2 = gf_r32(0x18);
        uint32_t newpos = pos2 + step;
        gf_w32(0x40, newpos);

        if ((int32_t)i2 < (int32_t)n2) {
            continue;
        }
        break;
    }

    return 0;
}
