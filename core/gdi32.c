/* gdi32 shims: memory DCs, DIB sections, TrueType text (Liberation Sans stands in for Arial),
 * and SetDIBitsToDevice presenting to the host framebuffer. */
#define _GNU_SOURCE
#include "win.h"
#include <math.h>
#include <pthread.h>
#define STB_TRUETYPE_IMPLEMENTATION
#define STBTT_STATIC
#include "../third_party/stb_truetype.h"

#ifdef __EMSCRIPTEN__
static const unsigned char font_regular[] = {
#embed FONT_REGULAR
}, font_bold[] = {
#embed FONT_BOLD
};
#else
__asm__(".section .rodata\n.balign 16\n.global font_regular\nfont_regular:\n.incbin \"" FONT_DIR "/LiberationSans-Regular.ttf\"\n"
        ".balign 16\n.global font_bold\nfont_bold:\n.incbin \"" FONT_DIR "/LiberationSans-Bold.ttf\"\n.previous");
extern const unsigned char font_regular[], font_bold[];
#endif

uint32_t *g_screen;   /* in the game heap: the screen DC hands it out */
void screen_init(void) { if (!g_screen) g_screen = calloc(SCREEN_W * SCREEN_H, 4); }

struct dib { int w, h, bpp, stride, topdown; uint8_t *bits; uint32_t pal[256]; DWORD masks[3]; };
struct font { int height, weight, quality, bold; float scale; int ascent, descent; char face[32]; };
struct dc { int kind; struct dib *dib; struct font *font; uint32_t text, bk; int bkmode; HGDIOBJ bmp_h, font_h; struct dib tmpdib; };
enum { G_DC = 1, G_BITMAP, G_FONT, G_STOCK };
#define GMAX 4096
static struct { int type; void *p; } g_objs[GMAX];
static pthread_mutex_t g_glock = PTHREAD_MUTEX_INITIALIZER;
static HGDIOBJ gobj_new(int type, void *p) {
    pthread_mutex_lock(&g_glock);
    for (int i = 1; i < GMAX; i++) if (!g_objs[i].type) { g_objs[i].type = type; g_objs[i].p = p; pthread_mutex_unlock(&g_glock); return (HGDIOBJ)(uintptr_t)(0x30000000 + i * 4); }
    pthread_mutex_unlock(&g_glock);
    yfatal("out of GDI objects");
}
static void *gobj_get(HGDIOBJ h, int type) {
    uintptr_t v = (uintptr_t)h; if (v < 0x30000000 || v >= 0x30000000 + GMAX * 4) return NULL;
    int i = (v - 0x30000000) / 4; return g_objs[i].type == type ? g_objs[i].p : NULL;
}
static int gobj_type(HGDIOBJ h) { uintptr_t v = (uintptr_t)h; if (v < 0x30000000 || v >= 0x30000000 + GMAX * 4) return 0; return g_objs[(v - 0x30000000) / 4].type; }
static void gobj_free(HGDIOBJ h) { uintptr_t v = (uintptr_t)h; if (gobj_type(h)) g_objs[(v - 0x30000000) / 4].type = 0; }

static stbtt_fontinfo g_fi_regular, g_fi_bold; static int g_fonts_ready;
#define FI(f) ((f)->bold ? &g_fi_bold : &g_fi_regular)   /* fonts live in the game heap, so no host pointers in them */
static struct font g_default_font;
static void fonts_init(void) {
    if (g_fonts_ready) return;
    stbtt_InitFont(&g_fi_regular, font_regular, 0);
    stbtt_InitFont(&g_fi_bold, font_bold, 0);
    g_fonts_ready = 1;
}
static void font_setup(struct font *f) {
    fonts_init();
    f->bold = f->weight >= 600;
    int h = f->height ? f->height : -16;
    f->scale = h < 0 ? stbtt_ScaleForMappingEmToPixels(FI(f), -h) : stbtt_ScaleForPixelHeight(FI(f), h);
    int asc, desc, gap; stbtt_GetFontVMetrics(FI(f), &asc, &desc, &gap);
    /* GDI uses the OS/2 win metrics for cell height; Liberation matches Arial's */
    int wa = 0, wd = 0;
    int os2 = stbtt__find_table(FI(f)->data, FI(f)->fontstart, "OS/2");
    if (os2) { wa = ttUSHORT(FI(f)->data + os2 + 74); wd = ttUSHORT(FI(f)->data + os2 + 76); }
    if (!wa) { wa = asc; wd = -desc; }
    if (h > 0) f->scale = (float)h / (wa + wd);
    f->ascent = (int)lroundf(wa * f->scale); f->descent = (int)lroundf(wd * f->scale);
}

/* ---------------- DCs ---------------- */
extern int g_555;   /* the screen has 5 bits of green */
HDC gdi_dc_for_memory(uint8_t *bits, int w, int h, int bpp, int stride) {
    struct dc *d = (calloc)(1, sizeof *d);
    d->kind = 2; d->tmpdib.w = w; d->tmpdib.h = h; d->tmpdib.bpp = bpp; d->tmpdib.stride = stride; d->tmpdib.bits = bits; d->tmpdib.topdown = 1;
    if (bpp == 16) { d->tmpdib.masks[0] = g_555 ? 0x7c00 : 0xf800; d->tmpdib.masks[1] = g_555 ? 0x3e0 : 0x7e0; d->tmpdib.masks[2] = 0x1f; }
    d->dib = &d->tmpdib; d->text = 0; d->bk = 0xffffff; d->bkmode = 2;
    return gobj_new(G_DC, d);
}
void gdi_dc_release(HDC h) { struct dc *d = gobj_get(h, G_DC); if (d) { (free)(d); gobj_free(h); } }
static HDC g_screen_dc;
static HDC screen_dc(void) {
    screen_init();
    if (!g_screen_dc) { g_screen_dc = gdi_dc_for_memory((uint8_t *)g_screen, SCREEN_W, SCREEN_H, 32, SCREEN_W * 4); ((struct dc *)gobj_get(g_screen_dc, G_DC))->kind = 1; }
    return g_screen_dc;
}
WAPI("user32.dll", HDC, GetDC, (HWND h)) { return screen_dc(); }
WAPI("user32.dll", int, ReleaseDC, (HWND h, HDC dc)) { return 1; }
WAPI("user32.dll", HDC, BeginPaint, (HWND h, BYTE *ps)) { memset(ps, 0, 64); *(HDC *)ps = screen_dc(); RECT *r = (RECT *)(ps + 8); r->right = SCREEN_W; r->bottom = SCREEN_H; if (g_repaint.right) *r = g_repaint; return screen_dc(); }
WAPI("user32.dll", BOOL, EndPaint, (HWND h, const BYTE *ps)) { return TRUE; }

WAPI("gdi32.dll", HDC, CreateCompatibleDC, (HDC h)) {
    struct dc *d = (calloc)(1, sizeof *d); d->text = 0; d->bk = 0xffffff; d->bkmode = 2;
    return gobj_new(G_DC, d);
}
WAPI("gdi32.dll", BOOL, DeleteDC, (HDC h)) { struct dc *d = gobj_get(h, G_DC); if (!d || h == g_screen_dc) return FALSE; (free)(d); gobj_free(h); return TRUE; }
WAPI("gdi32.dll", int, GetDeviceCaps, (HDC h, int i)) {
    switch (i) {
    case 2: return 1; case 4: return 320; case 6: return 240; case 8: return SCREEN_W; case 10: return SCREEN_H;
    case 12: return 32; case 14: return 1; case 24: return -1; case 38: return 0x7e99; case 88: case 90: return 96;
    case 104: return 0; case 116: return 60;
    }
    return 0;
}
WAPI("gdi32.dll", UINT, GetSystemPaletteEntries, (HDC h, UINT start, UINT n, void *e)) { if (e) memset(e, 0, n * 4); return 0; }
WAPI("gdi32.dll", int, SetBkMode, (HDC h, int m)) { struct dc *d = gobj_get(h, G_DC); if (!d) return 0; int o = d->bkmode; d->bkmode = m; return o; }
WAPI("gdi32.dll", DWORD, SetTextColor, (HDC h, DWORD c)) { struct dc *d = gobj_get(h, G_DC); if (!d) return 0xFFFFFFFF; DWORD o = d->text; d->text = c; return o; }
WAPI("gdi32.dll", DWORD, SetBkColor, (HDC h, DWORD c)) { struct dc *d = gobj_get(h, G_DC); if (!d) return 0xFFFFFFFF; DWORD o = d->bk; d->bk = c; return o; }

/* ---------------- objects ---------------- */
WAPI("gdi32.dll", HBITMAP, CreateDIBSection, (HDC hdc, const BYTE *bmi, UINT usage, void **bits, HANDLE sec, DWORD off)) {
    const LONG *hdr = (const LONG *)bmi;
    struct dib *b = (calloc)(1, sizeof *b);
    b->w = hdr[1]; b->h = hdr[2] < 0 ? -hdr[2] : hdr[2]; b->topdown = hdr[2] < 0;
    b->bpp = *(const WORD *)(bmi + 14);
    DWORD comp = hdr[4];
    b->stride = ((b->w * b->bpp + 31) / 32) * 4;
    if (b->bpp <= 8) { int n = hdr[8] ? hdr[8] : 1 << b->bpp; memcpy(b->pal, bmi + hdr[0], n * 4); }
    if (b->bpp == 16) { if (comp == 3) memcpy(b->masks, bmi + hdr[0], 12); else { b->masks[0] = 0x7c00; b->masks[1] = 0x3e0; b->masks[2] = 0x1f; } }
    b->bits = calloc(1, (size_t)b->stride * b->h);
    if (bits) *bits = b->bits;
    TRACE("CreateDIBSection %dx%d %dbpp topdown=%d", b->w, b->h, b->bpp, b->topdown);
    return gobj_new(G_BITMAP, b);
}
WAPI("gdi32.dll", HFONT, CreateFontA, (int h, int w, int esc, int ori, int weight, DWORD italic, DWORD underline, DWORD strike,
                                     DWORD charset, DWORD outp, DWORD clipp, DWORD quality, DWORD pitch, const char *face)) {
    struct font *f = (calloc)(1, sizeof *f);
    f->height = h; f->weight = weight; f->quality = quality;
    if (face) strncpy(f->face, face, 31);
    font_setup(f);
    TRACE("CreateFontA(%d, weight %d, quality %u, %s) ascent=%d descent=%d", h, weight, quality, f->face, f->ascent, f->descent);
    return gobj_new(G_FONT, f);
}
WAPI("gdi32.dll", HGDIOBJ, GetStockObject, (int i)) { return (HGDIOBJ)(uintptr_t)(0x3f000000 + i); }
WAPI("gdi32.dll", HGDIOBJ, SelectObject, (HDC hdc, HGDIOBJ o)) {
    struct dc *d = gobj_get(hdc, G_DC); if (!d) return NULL;
    switch (gobj_type(o)) {
    case G_BITMAP: { HGDIOBJ old = d->bmp_h; d->bmp_h = o; d->dib = gobj_get(o, G_BITMAP); return old ? old : (HGDIOBJ)0x3f000100; }
    case G_FONT: { HGDIOBJ old = d->font_h; d->font_h = o; d->font = gobj_get(o, G_FONT); return old ? old : (HGDIOBJ)0x3f00000d; }
    }
    if ((uintptr_t)o == 0x3f000100) { HGDIOBJ old = d->bmp_h; d->bmp_h = NULL; d->dib = d->kind ? &d->tmpdib : NULL; return old; }
    if ((uintptr_t)o >= 0x3f000000) { if ((uintptr_t)o == 0x3f00000d || (uintptr_t)o == 0x3f00000e || (uintptr_t)o == 0x3f000011) { HGDIOBJ old = d->font_h; d->font_h = NULL; d->font = NULL; return old; } return o; }
    return NULL;
}
WAPI("gdi32.dll", BOOL, DeleteObject, (HGDIOBJ o)) {
    switch (gobj_type(o)) {
    case G_BITMAP: { struct dib *b = gobj_get(o, G_BITMAP); free(b->bits); (free)(b); break; }
    case G_FONT: (free)(gobj_get(o, G_FONT)); break;
    default: return TRUE;
    }
    gobj_free(o); return TRUE;
}

/* ---------------- pixels ---------------- */
static inline uint32_t dib_get(struct dib *b, int x, int y) {
    uint8_t *row = b->bits + (size_t)(b->topdown ? y : b->h - 1 - y) * b->stride;
    switch (b->bpp) {
    case 32: return ((uint32_t *)row)[x] & 0xffffff;
    case 24: return row[x * 3] | row[x * 3 + 1] << 8 | row[x * 3 + 2] << 16;
    case 16: { uint16_t p = ((uint16_t *)row)[x];
        if (b->masks[1] == 0x7e0) return ((p >> 11) & 31) * 255 / 31 << 16 | ((p >> 5) & 63) * 255 / 63 << 8 | (p & 31) * 255 / 31;
        return ((p >> 10) & 31) * 255 / 31 << 16 | ((p >> 5) & 31) * 255 / 31 << 8 | (p & 31) * 255 / 31; }
    case 8: return b->pal[row[x]] & 0xffffff;
    }
    return 0;
}
static int pal_nearest(struct dib *b, uint32_t c) {
    int best = 0, bd = 1 << 30, n = 1 << b->bpp;
    for (int i = 0; i < n; i++) { int dr = ((b->pal[i] >> 16) & 255) - ((c >> 16) & 255), dg = ((b->pal[i] >> 8) & 255) - ((c >> 8) & 255), db = (b->pal[i] & 255) - (c & 255);
        int d = dr * dr + dg * dg + db * db; if (d < bd) { bd = d; best = i; } }
    return best;
}
static inline void dib_put(struct dib *b, int x, int y, uint32_t c) {
    uint8_t *row = b->bits + (size_t)(b->topdown ? y : b->h - 1 - y) * b->stride;
    switch (b->bpp) {
    case 32: ((uint32_t *)row)[x] = c; break;
    case 24: row[x * 3] = c; row[x * 3 + 1] = c >> 8; row[x * 3 + 2] = c >> 16; break;
    case 16: { int r = (c >> 16) & 255, g = (c >> 8) & 255, bl = c & 255;
        ((uint16_t *)row)[x] = b->masks[1] == 0x7e0 ? (r >> 3) << 11 | (g >> 2) << 5 | bl >> 3 : (r >> 3) << 10 | (g >> 3) << 5 | bl >> 3; break; }
    case 8: row[x] = pal_nearest(b, c); break;
    }
}
static inline uint32_t colorref_to_rgb(DWORD c) { return (c & 0xff) << 16 | (c & 0xff00) | (c >> 16 & 0xff); }

/* ---------------- text ---------------- */
static int glyph_advance(struct font *f, int cp) { int adv, lsb; stbtt_GetCodepointHMetrics(FI(f), cp, &adv, &lsb); return (int)lroundf(adv * f->scale); }
static struct font *dc_font(struct dc *d) {
    if (d->font) return d->font;
    if (!g_default_font.height) { g_default_font.height = -12; g_default_font.weight = 700; font_setup(&g_default_font); }
    return &g_default_font;
}
WAPI("gdi32.dll", BOOL, GetTextExtentPoint32W, (HDC hdc, const WCHAR *s, int n, SIZE *sz)) {
    struct dc *d = gobj_get(hdc, G_DC); if (!d) return FALSE;
    struct font *f = dc_font(d);
    int w = 0; for (int i = 0; i < n; i++) w += glyph_advance(f, s[i]);
    sz->cx = w; sz->cy = f->ascent + f->descent;
    return TRUE;
}
WAPI("gdi32.dll", BOOL, TextOutW, (HDC hdc, int x, int y, const WCHAR *s, int n)) {
    struct dc *d = gobj_get(hdc, G_DC); if (!d || !d->dib) return FALSE;
    struct font *f = dc_font(d);
    struct dib *b = d->dib;
    uint32_t tc = colorref_to_rgb(d->text), bc = colorref_to_rgb(d->bk);
    int pen = x, base = y + f->ascent;
    if (d->bkmode == 2) {
        int w = 0; for (int i = 0; i < n; i++) w += glyph_advance(f, s[i]);
        for (int yy = y; yy < y + f->ascent + f->descent; yy++) for (int xx = x; xx < x + w; xx++)
            if (xx >= 0 && yy >= 0 && xx < b->w && yy < b->h) dib_put(b, xx, yy, bc);
    }
    int aa = f->quality != 3; /* NONANTIALIASED_QUALITY */
    for (int i = 0; i < n; i++) {
        int gw = 0, gh = 0, gx = 0, gy = 0;
        unsigned char *bm = stbtt_GetCodepointBitmap(FI(f), f->scale, f->scale, s[i], &gw, &gh, &gx, &gy);
        if (!bm) { pen += glyph_advance(f, s[i]); continue; } /* blank glyph (space) */
        for (int r = 0; r < gh; r++) for (int c = 0; c < gw; c++) {
            int a = bm[r * gw + c]; if (!a) continue;
            int px = pen + gx + c, py = base + gy + r;
            if (px < 0 || py < 0 || px >= b->w || py >= b->h) continue;
            if (!aa || a == 255) { if (a >= 128) dib_put(b, px, py, tc); continue; }
            uint32_t o = dib_get(b, px, py);
            uint32_t m = 0;
            for (int sh = 0; sh < 24; sh += 8) m |= ((((tc >> sh) & 255) * a + ((o >> sh) & 255) * (255 - a)) / 255) << sh;
            dib_put(b, px, py, m);
        }
        stbtt_FreeBitmap(bm, NULL);
        pen += glyph_advance(f, s[i]);
    }
    return TRUE;
}

/* ---------------- blit to the screen ---------------- */
void gdi_present_screen(void) { screen_init(); host_present_xrgb(g_screen, SCREEN_W, SCREEN_H, SCREEN_W); }
WAPI("gdi32.dll", int, SetDIBitsToDevice, (HDC hdc, int xd, int yd, DWORD w, DWORD h, int xs, int ys, UINT start, UINT lines, const void *bits, const BYTE *bmi, UINT usage)) {
    struct dc *d = gobj_get(hdc, G_DC); if (!d || !d->dib) return 0;
    const LONG *hdr = (const LONG *)bmi;
    struct dib src = {0};
    src.w = hdr[1]; src.h = hdr[2] < 0 ? -hdr[2] : hdr[2]; src.topdown = hdr[2] < 0; src.bpp = *(const WORD *)(bmi + 14);
    src.stride = ((src.w * src.bpp + 31) / 32) * 4; src.bits = (uint8_t *)bits;
    if (src.bpp <= 8) memcpy(src.pal, bmi + hdr[0], (hdr[8] ? hdr[8] : 1 << src.bpp) * 4);
    if (src.bpp == 16) { if (hdr[4] == 3) memcpy(src.masks, bmi + hdr[0], 12); else { src.masks[0] = 0x7c00; src.masks[1] = 0x3e0; src.masks[2] = 0x1f; } }
    struct dib *dst = d->dib;
    for (DWORD r = 0; r < h; r++) {
        int sy = src.topdown ? ys + (int)r : (src.h - 1) - (ys + (int)h - 1 - (int)r);
        /* dib_get handles bottom-up flipping itself, so convert to "top-down row index" */
        int srow = src.topdown ? sy : src.h - 1 - sy;
        (void)srow;
        int dy = yd + r; if (dy < 0 || dy >= dst->h) continue;
        int top_row = src.topdown ? ys + (int)r : src.h - (ys + (int)h) + (int)r;
        if (top_row < 0 || top_row >= src.h) continue;
        for (DWORD c = 0; c < w; c++) {
            int dx = xd + c, sx = xs + c; if (dx < 0 || dx >= dst->w || sx >= src.w) continue;
            dib_put(dst, dx, dy, dib_get(&src, sx, top_row));
        }
    }
    if (d->kind == 1) gdi_present_screen();
    return h;
}
