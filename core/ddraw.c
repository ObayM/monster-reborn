/* DirectDraw (v1 interfaces) implemented in software: surfaces are plain memory, the primary
 * surface is pushed to the host framebuffer whenever the game finishes drawing to it. */
#define _GNU_SOURCE
#include "win.h"

extern uint32_t *g_screen;
void screen_init(void);
void gdi_present_screen(void);
HDC gdi_dc_for_memory(uint8_t *bits, int w, int h, int bpp, int stride);
void gdi_dc_release(HDC h);

#define DD_OK 0
#define DDERR_GENERIC E_FAIL
#define DDERR_INVALIDPARAMS ((HRESULT)0x80070057)
#define DDERR_UNSUPPORTED E_NOTIMPL
#define DDERR_NOTFOUND ((HRESULT)0x887600ff)
#define DDERR_NOCOLORKEY ((HRESULT)0x887600d7)
#define DDERR_NOCLIPPERATTACHED ((HRESULT)0x887600cd)

static int g_mode_w = SCREEN_W, g_mode_h = SCREEN_H, g_mode_bpp = 32;
int g_555;
/* YGO_BPP=15|16|24|32: the only fullscreen depth on offer (15 is 16 bit without the sixth green bit), 0: none, so windowed */
static int mode_ok(int bpp) {
    static int only = -1;
    if (only < 0) { const char *e = getenv("YGO_BPP"); only = e ? atoi(e) : 1; g_555 = only == 15; }
    return only == 1 ? bpp == 16 || bpp == 32 : bpp == (only == 15 ? 16 : only);
}

struct dds {
    void **vtbl; LONG ref;
    int w, h, pitch, bpp; uint8_t *bits; DWORD caps;
    int primary; struct dds *back;
    int has_ck; DWORD ck_lo, ck_hi;
    HDC dc; void *clipper, *palette;
};
struct ddobj { void **vtbl; LONG ref; HWND hwnd; DWORD coop; };
struct ddclip { void **vtbl; LONG ref; HWND hwnd; };

static void fill_pf(DWORD *pf, int bpp) {
    memset(pf, 0, 32); pf[0] = 32; pf[1] = 0x40 /*DDPF_RGB*/; pf[3] = bpp;
    if (bpp == 16) { pf[4] = g_555 ? 0x7c00 : 0xf800; pf[5] = g_555 ? 0x3e0 : 0x7e0; pf[6] = 0x1f; }
    else if (bpp == 8) { pf[1] |= 0x20; }
    else { pf[4] = 0xff0000; pf[5] = 0xff00; pf[6] = 0xff; }
}
/* DDSURFACEDESC field offsets (v1, 108 bytes) */
enum { SD_SIZE = 0, SD_FLAGS = 1, SD_HEIGHT = 2, SD_WIDTH = 3, SD_PITCH = 4, SD_BACKBUF = 5, SD_REFRESH = 6, SD_SURFACE = 9, SD_CKSRC = 16, SD_PF = 18, SD_CAPS = 26 };
static void fill_desc(struct dds *s, DWORD *d) {
    DWORD size = d[SD_SIZE]; if (size < 108 || size > 124) size = 108;
    memset(d, 0, size); d[SD_SIZE] = size;
    d[SD_FLAGS] = 0x1 | 0x2 | 0x4 | 0x8 | 0x1000; /* CAPS|HEIGHT|WIDTH|PITCH|PIXELFORMAT */
    d[SD_HEIGHT] = s->h; d[SD_WIDTH] = s->w; d[SD_PITCH] = s->pitch;
    fill_pf(d + SD_PF, s->bpp); d[SD_CAPS] = s->caps;
    if (s->has_ck) { d[SD_FLAGS] |= 0x10000; d[SD_CKSRC] = s->ck_lo; d[SD_CKSRC + 1] = s->ck_hi; }
}
static inline DWORD px_get(const uint8_t *p, int bytes) { return bytes == 4 ? *(const uint32_t *)p : bytes == 2 ? *(const uint16_t *)p : bytes == 3 ? *(const uint16_t *)p | (DWORD)p[2] << 16 : *p; }
static inline void px_put(uint8_t *p, int bytes, DWORD v) { if (bytes == 4) *(uint32_t *)p = v; else if (bytes == 2) *(uint16_t *)p = v; else { *p = v; if (bytes == 3) { p[1] = v >> 8; p[2] = v >> 16; } } }
static void present(struct dds *s) {
    screen_init();
    if (s->bpp == 32) {
        for (int y = 0; y < s->h && y < SCREEN_H; y++) memcpy(g_screen + y * SCREEN_W, s->bits + (size_t)y * s->pitch, (s->w < SCREEN_W ? s->w : SCREEN_W) * 4);
    } else if (s->bpp == 16) {
        static uint32_t *lut;
        if (!lut) {
            lut = (malloc)(65536 * 4);
            for (unsigned p = 0; p < 65536; p++) lut[p] = g_555 ? ((p >> 10 & 31) * 255 / 31) << 16 | ((p >> 5 & 31) * 255 / 31) << 8 | ((p & 31) * 255 / 31) : ((p >> 11) * 255 / 31) << 16 | (((p >> 5) & 63) * 255 / 63) << 8 | ((p & 31) * 255 / 31);
        }
        int w = s->w < SCREEN_W ? s->w : SCREEN_W;
        for (int y = 0; y < s->h && y < SCREEN_H; y++) {
            uint16_t *src = (uint16_t *)(s->bits + (size_t)y * s->pitch); uint32_t *dst = g_screen + y * SCREEN_W;
            for (int x = 0; x < w; x++) dst[x] = lut[src[x]];
        }
    } else if (s->bpp == 24) {
        for (int y = 0; y < s->h && y < SCREEN_H; y++) for (int x = 0; x < s->w && x < SCREEN_W; x++) g_screen[y * SCREEN_W + x] = px_get(s->bits + (size_t)y * s->pitch + x * 3, 3);
    }
    gdi_present_screen();
}

/* ======================= surfaces ======================= */
#define SURF_UNIMPL(n) COMFN(HRESULT, surf_unimpl_##n, (void *t)) { yfatal("IDirectDrawSurface method #%d not implemented", n); }
SURF_UNIMPL(3) SURF_UNIMPL(4) SURF_UNIMPL(6) SURF_UNIMPL(8) SURF_UNIMPL(9) SURF_UNIMPL(10) SURF_UNIMPL(19) SURF_UNIMPL(23)
SURF_UNIMPL(30) SURF_UNIMPL(33) SURF_UNIMPL(34) SURF_UNIMPL(35)

static void guid_log(const char *what, const GUID *g) {
    ylog("%s {%08x-%04x-%04x-%02x%02x-%02x%02x%02x%02x%02x%02x}", what, g->Data1, g->Data2, g->Data3, g->Data4[0], g->Data4[1], g->Data4[2], g->Data4[3], g->Data4[4], g->Data4[5], g->Data4[6], g->Data4[7]);
}
COMFN(HRESULT, surf_QueryInterface, (struct dds *s, const GUID *iid, void **out)) {
    if (iid->Data1 == 0x6C14DB81 || iid->Data1 == 0) { s->ref++; *out = s; return S_OK; }
    guid_log("IDirectDrawSurface::QueryInterface unsupported", iid); *out = NULL; return E_NOINTERFACE;
}
COMFN(ULONG, surf_AddRef, (struct dds *s)) { return ++s->ref; }
COMFN(ULONG, surf_Release, (struct dds *s)) {
    LONG r = --s->ref;
    if (r <= 0) { if (s->back) surf_Release(s->back); free(s->bits); free(s); return 0; }
    return r;
}
static int clip_rects(struct dds *d, RECT *dr, RECT *sr, struct dds *s) {
    /* 1:1 copy clipping: keeps src aligned with dst */
    if (dr->left < 0) { if (sr) sr->left -= dr->left; dr->left = 0; }
    if (dr->top < 0) { if (sr) sr->top -= dr->top; dr->top = 0; }
    if (dr->right > d->w) { if (sr) sr->right -= dr->right - d->w; dr->right = d->w; }
    if (dr->bottom > d->h) { if (sr) sr->bottom -= dr->bottom - d->h; dr->bottom = d->h; }
    if (sr && s) {
        if (sr->left < 0) { dr->left -= sr->left; sr->left = 0; }
        if (sr->top < 0) { dr->top -= sr->top; sr->top = 0; }
        if (sr->right > s->w) { dr->right -= sr->right - s->w; sr->right = s->w; }
        if (sr->bottom > s->h) { dr->bottom -= sr->bottom - s->h; sr->bottom = s->h; }
    }
    return dr->left < dr->right && dr->top < dr->bottom;
}
static void blit(struct dds *d, RECT dr, struct dds *s, RECT sr, int use_ck, DWORD lo, DWORD hi) {
    int bytes = d->bpp / 8, sbytes = s->bpp / 8;
    DWORD mask = s->bpp == 32 ? 0xffffff : 0xffffffff;
    int dw = dr.right - dr.left, dh = dr.bottom - dr.top, sw = sr.right - sr.left, sh = sr.bottom - sr.top;
    if (dw <= 0 || dh <= 0 || sw <= 0 || sh <= 0) return;
    int stretch = dw != sw || dh != sh;
    for (int y = 0; y < dh; y++) {
        int dy = dr.top + y, sy = sr.top + (stretch ? (int)((int64_t)y * sh / dh) : y);
        if (dy < 0 || dy >= d->h || sy < 0 || sy >= s->h) continue;
        uint8_t *drow = d->bits + (size_t)dy * d->pitch, *srow = s->bits + (size_t)sy * s->pitch;
        if (!stretch && !use_ck && bytes == sbytes && dr.left >= 0 && dr.right <= d->w && sr.left >= 0 && sr.right <= s->w) {
            memmove(drow + dr.left * bytes, srow + sr.left * bytes, (size_t)dw * bytes); continue;
        }
        for (int x = 0; x < dw; x++) {
            int dx = dr.left + x, sx = sr.left + (stretch ? (int)((int64_t)x * sw / dw) : x);
            if (dx < 0 || dx >= d->w || sx < 0 || sx >= s->w) continue;
            DWORD v = px_get(srow + sx * sbytes, sbytes);
            if (use_ck && (v & mask) >= (lo & mask) && (v & mask) <= (hi & mask)) continue;
            px_put(drow + dx * bytes, bytes, v);
        }
    }
}
COMFN(HRESULT, surf_Blt, (struct dds *d, RECT *pdr, struct dds *s, RECT *psr, DWORD flags, DWORD *fx)) {
    RECT dr = pdr ? *pdr : (RECT){ 0, 0, d->w, d->h };
    if (flags & 0x400) { /* DDBLT_COLORFILL */
        DWORD c = fx ? fx[20] : 0; int bytes = d->bpp / 8;
        if (!clip_rects(d, &dr, NULL, NULL)) return DD_OK;
        for (int y = dr.top; y < dr.bottom; y++) { uint8_t *row = d->bits + (size_t)y * d->pitch + dr.left * bytes; for (int x = 0; x < dr.right - dr.left; x++) px_put(row + x * bytes, bytes, c); }
    } else if (s) {
        RECT sr = psr ? *psr : (RECT){ 0, 0, s->w, s->h };
        int use_ck = 0; DWORD lo = 0, hi = 0;
        if (flags & 0x8000) { use_ck = s->has_ck; lo = s->ck_lo; hi = s->ck_hi; }
        if ((flags & 0x10000) && fx) { use_ck = 1; lo = fx[23]; hi = fx[24]; }
        if (flags & 0x800) TRACE("Blt with DDFX %08x", fx ? fx[1] : 0);
        blit(d, dr, s, sr, use_ck, lo, hi);
    } else { TRACE("Blt flags %08x without source", flags); }
    if (d->primary) present(d);
    return DD_OK;
}
COMFN(HRESULT, surf_BltFast, (struct dds *d, DWORD x, DWORD y, struct dds *s, RECT *psr, DWORD trans)) {
    if (!s) return DDERR_INVALIDPARAMS;
    RECT sr = psr ? *psr : (RECT){ 0, 0, s->w, s->h };
    RECT dr = { x, y, x + (sr.right - sr.left), y + (sr.bottom - sr.top) };
    if (!clip_rects(d, &dr, &sr, s)) return DD_OK;
    blit(d, dr, s, sr, (trans & 1) && s->has_ck, s->ck_lo, s->ck_hi);
    if (d->primary) present(d);
    return DD_OK;
}
COMFN(HRESULT, surf_Flip, (struct dds *s, struct dds *target, DWORD flags)) {
    struct dds *b = target ? target : s->back;
    if (!b) return DDERR_GENERIC;
    uint8_t *t = s->bits; s->bits = b->bits; b->bits = t;
    present(s);
    return DD_OK;
}
COMFN(HRESULT, surf_GetAttachedSurface, (struct dds *s, DWORD *caps, struct dds **out)) {
    if (s->back) { s->back->ref++; *out = s->back; return DD_OK; }
    *out = NULL; return DDERR_NOTFOUND;
}
COMFN(HRESULT, surf_GetBltStatus, (struct dds *s, DWORD f)) { return DD_OK; }
COMFN(HRESULT, surf_GetCaps, (struct dds *s, DWORD *caps)) { *caps = s->caps; return DD_OK; }
COMFN(HRESULT, surf_GetClipper, (struct dds *s, void **c)) { *c = s->clipper; return s->clipper ? DD_OK : DDERR_NOCLIPPERATTACHED; }
COMFN(HRESULT, surf_GetColorKey, (struct dds *s, DWORD flags, DWORD *ck)) { if (!s->has_ck) return DDERR_NOCOLORKEY; ck[0] = s->ck_lo; ck[1] = s->ck_hi; return DD_OK; }
COMFN(HRESULT, surf_GetDC, (struct dds *s, HDC *out)) { s->dc = gdi_dc_for_memory(s->bits, s->w, s->h, s->bpp, s->pitch); *out = s->dc; return DD_OK; }
COMFN(HRESULT, surf_GetFlipStatus, (struct dds *s, DWORD f)) { return DD_OK; }
COMFN(HRESULT, surf_GetPalette, (struct dds *s, void **p)) { *p = s->palette; return s->palette ? DD_OK : DDERR_GENERIC; }
COMFN(HRESULT, surf_GetPixelFormat, (struct dds *s, DWORD *pf)) { fill_pf(pf, s->bpp); return DD_OK; }
COMFN(HRESULT, surf_GetSurfaceDesc, (struct dds *s, DWORD *d)) { fill_desc(s, d); return DD_OK; }
COMFN(HRESULT, surf_IsLost, (struct dds *s)) { return DD_OK; }
COMFN(HRESULT, surf_Lock, (struct dds *s, RECT *r, DWORD *d, DWORD flags, HANDLE ev)) {
    fill_desc(s, d);
    d[SD_FLAGS] |= 0x800; /* DDSD_LPSURFACE */
    d[SD_SURFACE] = (DWORD)(s->bits + (r ? (size_t)r->top * s->pitch + r->left * (s->bpp / 8) : 0));
    return DD_OK;
}
COMFN(HRESULT, surf_ReleaseDC, (struct dds *s, HDC dc)) { gdi_dc_release(dc); s->dc = NULL; if (s->primary) present(s); return DD_OK; }
COMFN(HRESULT, surf_Restore, (struct dds *s)) { return DD_OK; }
COMFN(HRESULT, surf_SetClipper, (struct dds *s, void *c)) { s->clipper = c; return DD_OK; }
COMFN(HRESULT, surf_SetColorKey, (struct dds *s, DWORD flags, DWORD *ck)) {
    if (!ck) { s->has_ck = 0; return DD_OK; }
    s->has_ck = 1; s->ck_lo = ck[0]; s->ck_hi = ck[1]; return DD_OK;
}
COMFN(HRESULT, surf_SetPalette, (struct dds *s, void *p)) { s->palette = p; return DD_OK; }
COMFN(HRESULT, surf_Unlock, (struct dds *s, void *p)) { if (s->primary) present(s); return DD_OK; }

static void *surf_vtbl[36] = {
    surf_QueryInterface, surf_AddRef, surf_Release, surf_unimpl_3, surf_unimpl_4, surf_Blt, surf_unimpl_6, surf_BltFast,
    surf_unimpl_8, surf_unimpl_9, surf_unimpl_10, surf_Flip, surf_GetAttachedSurface, surf_GetBltStatus, surf_GetCaps, surf_GetClipper,
    surf_GetColorKey, surf_GetDC, surf_GetFlipStatus, surf_unimpl_19, surf_GetPalette, surf_GetPixelFormat, surf_GetSurfaceDesc, surf_unimpl_23,
    surf_IsLost, surf_Lock, surf_ReleaseDC, surf_Restore, surf_SetClipper, surf_SetColorKey, surf_unimpl_30, surf_SetPalette,
    surf_Unlock, surf_unimpl_33, surf_unimpl_34, surf_unimpl_35,
};
static struct dds *surf_new(int w, int h, int bpp, DWORD caps) {
    struct dds *s = calloc(1, sizeof *s);
    s->vtbl = GVTBL(surf_vtbl); s->ref = 1; s->w = w; s->h = h; s->bpp = bpp; s->caps = caps;
    s->pitch = ((w * (bpp / 8)) + 3) & ~3;
    s->bits = calloc(1, (size_t)s->pitch * h + 64);
    return s;
}

/* ======================= clipper / palette ======================= */
COMFN(HRESULT, clip_QI, (struct ddclip *c, const GUID *iid, void **out)) { c->ref++; *out = c; return S_OK; }
COMFN(ULONG, clip_AddRef, (struct ddclip *c)) { return ++c->ref; }
COMFN(ULONG, clip_Release, (struct ddclip *c)) { LONG r = --c->ref; if (r <= 0) { free(c); return 0; } return r; }
COMFN(HRESULT, clip_GetClipList, (struct ddclip *c, RECT *r, void *rgn, DWORD *sz)) { return DDERR_GENERIC; }
COMFN(HRESULT, clip_GetHWnd, (struct ddclip *c, HWND *h)) { *h = c->hwnd; return DD_OK; }
COMFN(HRESULT, clip_Initialize, (struct ddclip *c, void *dd, DWORD f)) { return DD_OK; }
COMFN(HRESULT, clip_IsClipListChanged, (struct ddclip *c, BOOL *b)) { *b = FALSE; return DD_OK; }
COMFN(HRESULT, clip_SetClipList, (struct ddclip *c, void *rgn, DWORD f)) { return DD_OK; }
COMFN(HRESULT, clip_SetHWnd, (struct ddclip *c, DWORD f, HWND h)) { c->hwnd = h; return DD_OK; }
static void *clip_vtbl[9] = { clip_QI, clip_AddRef, clip_Release, clip_GetClipList, clip_GetHWnd, clip_Initialize, clip_IsClipListChanged, clip_SetClipList, clip_SetHWnd };

/* ======================= IDirectDraw ======================= */
#define DD_UNIMPL(n) COMFN(HRESULT, dd_unimpl_##n, (void *t)) { yfatal("IDirectDraw method #%d not implemented", n); }
DD_UNIMPL(5) DD_UNIMPL(7) DD_UNIMPL(9) DD_UNIMPL(13) DD_UNIMPL(14) DD_UNIMPL(16)

COMFN(HRESULT, dd_QueryInterface, (struct ddobj *d, const GUID *iid, void **out)) {
    if (iid->Data1 == 0x6C14DB80 || iid->Data1 == 0) { d->ref++; *out = d; return S_OK; }
    guid_log("IDirectDraw::QueryInterface unsupported", iid); *out = NULL; return E_NOINTERFACE;
}
COMFN(ULONG, dd_AddRef, (struct ddobj *d)) { return ++d->ref; }
COMFN(ULONG, dd_Release, (struct ddobj *d)) { LONG r = --d->ref; if (r <= 0) { free(d); return 0; } return r; }
COMFN(HRESULT, dd_Compact, (struct ddobj *d)) { return DD_OK; }
COMFN(HRESULT, dd_CreateClipper, (struct ddobj *d, DWORD flags, struct ddclip **out, void *outer)) {
    struct ddclip *c = calloc(1, sizeof *c); c->vtbl = GVTBL(clip_vtbl); c->ref = 1; *out = c; return DD_OK;
}
COMFN(HRESULT, dd_CreateSurface, (struct ddobj *d, DWORD *desc, struct dds **out, void *outer)) {
    DWORD flags = desc[SD_FLAGS], caps = (flags & 1) ? desc[SD_CAPS] : 0;
    int bpp = g_mode_bpp;
    if ((flags & 0x1000) && desc[SD_PF + 3]) bpp = desc[SD_PF + 3];
    if (bpp != 16 && bpp != 32 && bpp != 8 && bpp != g_mode_bpp) { ylog("CreateSurface: unsupported %d bpp", bpp); return DDERR_UNSUPPORTED; }
    struct dds *s;
    if (caps & 0x200) { /* DDSCAPS_PRIMARYSURFACE */
        s = surf_new(g_mode_w, g_mode_h, g_mode_bpp, caps | 0x8000 /*VISIBLE*/);
        s->primary = 1;
        int nback = (flags & 0x20) ? desc[SD_BACKBUF] : 0;
        if (nback) s->back = surf_new(g_mode_w, g_mode_h, g_mode_bpp, 0x4 | 0x10 /*BACKBUFFER|FLIP*/);
        ylog("DirectDraw: primary surface %dx%d %dbpp, %d back buffer(s)", s->w, s->h, s->bpp, nback);
    } else {
        int w = (flags & 4) ? desc[SD_WIDTH] : g_mode_w, h = (flags & 2) ? desc[SD_HEIGHT] : g_mode_h;
        if (w <= 0 || h <= 0 || w > 16384 || h > 16384) {
            /* real DirectDraw refuses impossible sizes; the game relies on that for some sprites */
            uint32_t *sp = (uint32_t *)__builtin_frame_address(0);
            ylog("CreateSurface refused: %dx%d (flags %08x) caller=%p", w, h, flags, __builtin_return_address(0));
            for (int i = 0, n = 0; i < 400 && n < 10; i++) if (sp[i] >= 0x401000 && sp[i] < 0x5da000) { ylog("   stack[%d] = %08x", i, sp[i]); n++; }
            *out = NULL; return DDERR_INVALIDPARAMS;
        }
        s = surf_new(w, h, bpp, caps ? caps : 0x40);
        TRACE("CreateSurface %dx%d %dbpp caps=%08x", w, h, bpp, caps);
    }
    if (flags & 0x10000) { s->has_ck = 1; s->ck_lo = desc[SD_CKSRC]; s->ck_hi = desc[SD_CKSRC + 1]; }
    *out = s; return DD_OK;
}
COMFN(HRESULT, dd_EnumDisplayModes, (struct ddobj *d, DWORD flags, DWORD *filter, void *ctx, void *cb)) {
    static const int bpps[] = { 16, 24, 32 };
    DWORD *desc = malloc(27 * 4);
    for (int i = 0; i < 3; i++) {
        if (!mode_ok(bpps[i])) continue;
        memset(desc, 0, 27 * 4); desc[0] = 108;
        desc[SD_FLAGS] = 0x2 | 0x4 | 0x8 | 0x1000 | 0x40000; desc[SD_HEIGHT] = SCREEN_H; desc[SD_WIDTH] = SCREEN_W;
        desc[SD_PITCH] = SCREEN_W * bpps[i] / 8; desc[SD_REFRESH] = 60; fill_pf(desc + SD_PF, bpps[i]);
        if (!GCALL(CONV_STD, cb, desc, ctx)) break;
    }
    free(desc);
    return DD_OK;
}
COMFN(HRESULT, dd_FlipToGDISurface, (struct ddobj *d)) { return DD_OK; }
COMFN(HRESULT, dd_GetCaps, (struct ddobj *d, DWORD *drv, DWORD *hel)) {
    for (int i = 0; i < 2; i++) {
        DWORD *c = i ? hel : drv; if (!c) continue;
        DWORD size = c[0]; if (size < 16 || size > 380) size = 316;
        memset(c, 0, size); c[0] = size;
        c[1] = 0x40 | 0x200 | 0x4000000 | 0x400000; /* BLT | BLTSTRETCH | BLTCOLORFILL | COLORKEY */
        c[3] = 0x200 | 0x2000;                       /* DDCKEYCAPS_SRCBLT | SRCBLTCLRSPACE */
        if (size >= 68) { c[15] = 64 << 20; c[16] = 64 << 20; }
    }
    return DD_OK;
}
COMFN(HRESULT, dd_GetDisplayMode, (struct ddobj *d, DWORD *desc)) {
    DWORD size = desc[0]; if (size < 108 || size > 124) size = 108;
    memset(desc, 0, size); desc[0] = size;
    desc[SD_FLAGS] = 0x2 | 0x4 | 0x8 | 0x1000 | 0x40000; desc[SD_HEIGHT] = g_mode_h; desc[SD_WIDTH] = g_mode_w;
    desc[SD_PITCH] = g_mode_w * g_mode_bpp / 8; desc[SD_REFRESH] = 60; fill_pf(desc + SD_PF, g_mode_bpp);
    return DD_OK;
}
COMFN(HRESULT, dd_GetMonitorFrequency, (struct ddobj *d, DWORD *f)) { *f = 60; return DD_OK; }
COMFN(HRESULT, dd_GetVerticalBlankStatus, (struct ddobj *d, BOOL *b)) { *b = TRUE; return DD_OK; }
COMFN(HRESULT, dd_Initialize, (struct ddobj *d, void *guid)) { return DD_OK; }
COMFN(HRESULT, dd_RestoreDisplayMode, (struct ddobj *d)) { return DD_OK; }
COMFN(HRESULT, dd_SetCooperativeLevel, (struct ddobj *d, HWND h, DWORD flags)) { d->hwnd = h; d->coop = flags; ylog("DirectDraw: SetCooperativeLevel flags=%08x (%s)", flags, (flags & 1) ? "fullscreen" : "windowed"); return DD_OK; }
COMFN(HRESULT, dd_SetDisplayMode, (struct ddobj *d, DWORD w, DWORD h, DWORD bpp)) {
    ylog("DirectDraw: SetDisplayMode %ux%u %ubpp", w, h, bpp);
    if (w > SCREEN_W || h > SCREEN_H || !mode_ok(bpp)) return DDERR_UNSUPPORTED;
    g_mode_w = w; g_mode_h = h; g_mode_bpp = bpp; return DD_OK;
}
COMFN(HRESULT, dd_WaitForVerticalBlank, (struct ddobj *d, DWORD flags, HANDLE ev)) { return DD_OK; }
static void *dd_vtbl[23] = {
    dd_QueryInterface, dd_AddRef, dd_Release, dd_Compact, dd_CreateClipper, dd_unimpl_5, dd_CreateSurface, dd_unimpl_7,
    dd_EnumDisplayModes, dd_unimpl_9, dd_FlipToGDISurface, dd_GetCaps, dd_GetDisplayMode, dd_unimpl_13, dd_unimpl_14, dd_GetMonitorFrequency,
    dd_unimpl_16, dd_GetVerticalBlankStatus, dd_Initialize, dd_RestoreDisplayMode, dd_SetCooperativeLevel, dd_SetDisplayMode, dd_WaitForVerticalBlank,
};
void *ddraw_create(void) {
    struct ddobj *d = calloc(1, sizeof *d); d->vtbl = GVTBL(dd_vtbl); d->ref = 1;
    ylog("DirectDraw object created");
    return d;
}
