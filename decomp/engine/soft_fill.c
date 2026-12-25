/* Makes a rectangle of a surface lighter or darker by a colour (0xBBGGRR), in the surface's own pixel format */
#include "../decomp.h"

struct rect { int left, top, right, bottom; };
struct surface { uint32_t head; uint8_t *pixels; int pitch; };
struct tint { uint32_t in555, in24, in32; int darker; };

static uint16_t shade(int a, int b, int mask, int darker)
{
    int v = darker ? (a & mask) - (b & mask) : (a & mask) + (b & mask);
    return v < 0 ? 0 : v > mask ? mask : v;
}

static void tint565(struct surface *s, const struct rect *area, uint16_t c, int darker)
{
    struct rect buf, r = *(struct rect *)(uintptr_t)CALL(Canvas_ClipRect, s, &buf, area);
    int odd = r.left & 1, n = r.right - r.left - odd;
    n = odd + (n < 0 ? n & 7 : n);   /* a rectangle that misses the surface still touches a few pixels */
    for (int y = r.top; y < r.bottom; y++) {
        uint16_t *p = (uint16_t *)(s->pixels + y * s->pitch) + r.left;
        for (int i = 0; i < n; i++) p[i] = shade(p[i], c, 0xf800, darker) | shade(p[i], c, 0x7e0, darker) | shade(p[i], c, 0x1f, darker);
    }
}

static uint32_t tint(uint8_t *self, uint32_t c, struct rect *area, const struct tint *how)
{
    struct surface *s = (struct surface *)(self + 0xc);
    uint32_t swapped = (c & 0xff00ff00) | (c & 0xff) << 16 | (c >> 16 & 0xff);
    if (CALL(Surface_Lock, self)) return 1;
    switch (FIELD(int, self, 0x74)) {
    case 3: tint565(s, area, (c & 0xf8) << 8 | (c >> 8 & 0xfc) << 3 | (c >> 19 & 0x1f), how->darker); break;
    case 4: {
        uint32_t c16 = (c & 0xf8) << 7 | (c >> 8 & 0xf8) << 2 | (c >> 19 & 0x1f);
        CALL_CDECL(how->in555, c, s, c, c16, c16 << 16 | c16, area);
        break;
    }
    case 5: CALL_CDECL(how->in24, swapped, s, swapped, area); break;
    case 6: CALL_CDECL(how->in24, c, s, c, area); break;
    case 7: CALL_CDECL(how->in32, swapped, s, swapped, area); break;
    case 8: CALL_CDECL(how->in32, c, s, c, area); break;
    }
    CALL(Surface_Unlock, self);
    return 0;
}

GAME_FN(0x4ee1e0, THISCALL, uint32_t, Surface_Lighten, (uint8_t *self, uint32_t colour, struct rect *area))
{
    static const struct tint how = { AT_Surface_LightenRect555, AT_Surface_LightenRect24, AT_Surface_LightenRect32, 0 };
    return tint(self, colour, area, &how);
}

GAME_FN(0x4ee7e0, THISCALL, uint32_t, Surface_Darken, (uint8_t *self, uint32_t colour, struct rect *area))
{
    static const struct tint how = { AT_Surface_DarkenRect555, AT_Surface_DarkenRect24, AT_Surface_DarkenRect32, 1 };
    return tint(self, colour, area, &how);
}
