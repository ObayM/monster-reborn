#include "../decomp.h"

/* creates and registers the game window, then hooks its window procedure */
typedef struct Str16 {
    uint32_t tag; /* 0x00 */
    uint32_t buf; /* 0x04 */
    uint32_t len; /* 0x08 */
    uint32_t cap; /* 0x0c */
} Str16;
_Static_assert(offsetof(Str16, buf) == 4 && offsetof(Str16, len) == 8 && offsetof(Str16, cap) == 0xc, "Str16");

typedef struct WinInfo {
    Str16 strA;        /* 0x00 */
    Str16 strB;        /* 0x10 */
    int32_t field20;   /* 0x20 */
    int32_t field24;   /* 0x24 */
    int32_t style28;   /* 0x28 */
} WinInfo;
_Static_assert(offsetof(WinInfo, strB) == 0x10 && offsetof(WinInfo, field20) == 0x20 &&
               offsetof(WinInfo, field24) == 0x24 && offsetof(WinInfo, style28) == 0x28, "WinInfo");

typedef struct WinObj {
    uint32_t pad00;       /* 0x00 */
    uint32_t field04;     /* 0x04 */
    uint32_t hwnd;        /* 0x08 */
    uint8_t mode;         /* 0x0c */
    uint8_t pad0d[3];
    Str16 strA;           /* 0x10 */
    Str16 strB;           /* 0x20 */
    int32_t width;        /* 0x30 */
    int32_t height;       /* 0x34 */
    int32_t style;        /* 0x38 */
    uint8_t list;         /* 0x3c */
    uint8_t padList[0x29];
    uint8_t hasMenu;      /* 0x66 */
    uint8_t pad67;
    uint32_t oldProc;     /* 0x68 */
} WinObj;
_Static_assert(offsetof(WinObj, field04) == 4 && offsetof(WinObj, hwnd) == 8 &&
               offsetof(WinObj, mode) == 0xc && offsetof(WinObj, strA) == 0x10 &&
               offsetof(WinObj, strB) == 0x20 && offsetof(WinObj, width) == 0x30 &&
               offsetof(WinObj, height) == 0x34 && offsetof(WinObj, list) == 0x3c &&
               offsetof(WinObj, hasMenu) == 0x66 && offsetof(WinObj, oldProc) == 0x68, "WinObj");

typedef struct Rect32 {
    int32_t left;   /* 0x00 */
    int32_t top;    /* 0x04 */
    int32_t right;  /* 0x08 */
    int32_t bottom; /* 0x0c */
} Rect32;
_Static_assert(offsetof(Rect32, right) == 8 && offsetof(Rect32, bottom) == 0xc, "Rect32");

typedef struct WndClassExRaw {
    uint32_t cbSize;        /* 0x00 */
    uint32_t style;         /* 0x04 */
    uint32_t lpfnWndProc;   /* 0x08 */
    int32_t cbClsExtra;     /* 0x0c */
    int32_t cbWndExtra;     /* 0x10 */
    uint32_t hInstance;     /* 0x14 */
    uint32_t hIcon;         /* 0x18 */
    uint32_t hCursor;       /* 0x1c */
    uint32_t hbrBackground; /* 0x20 */
    uint32_t lpszMenuName;  /* 0x24 */
    uint32_t lpszClassName; /* 0x28 */
    uint32_t hIconSm;       /* 0x2c */
} WndClassExRaw;
_Static_assert(offsetof(WndClassExRaw, hIconSm) == 0x2c, "WndClassExRaw");

GAME_FN(0x566850, THISCALL, uint32_t, Window_Create_566850,
        (uint8_t *selfRaw, uint8_t *infoRaw, uint32_t parent)) {
    WinObj *self = (WinObj *)selfRaw;
    WinInfo *info = (WinInfo *)infoRaw;
    uint32_t hInstance = GAME_VAR(uint32_t, 0x5f3484);
    uint32_t lim;

    self->mode = GAME_VAR(uint8_t, 0xa5374c);

    lim = GAME_VAR(uint32_t, 0x5da354);
    CALL_THIS(0x403f40, (uint32_t)(uintptr_t)&self->strA,
              (uint32_t)(uintptr_t)&info->strA, 0, lim);

    lim = GAME_VAR(uint32_t, 0x5da354);
    CALL_THIS(0x403f40, (uint32_t)(uintptr_t)&self->strB,
              (uint32_t)(uintptr_t)&info->strB, 0, lim);

    self->width = info->field20;
    self->height = info->field24;
    self->style = info->style28;

    if (GAME_VAR(uint8_t, 0x5eceb8) != 0) {
        Str16 tmp;
        tmp.tag = info->strB.tag & 0xffu;
        tmp.buf = 0;
        tmp.len = 0;
        tmp.cap = 0;

        CALL_THIS(0x402850, (uint32_t)(uintptr_t)&tmp, 0);
        lim = GAME_VAR(uint32_t, 0x5da354);
        CALL_THIS(0x403f40, (uint32_t)(uintptr_t)&tmp,
                  (uint32_t)(uintptr_t)&info->strB, 0, lim);

        uint32_t standard = CALL_THIS(0x566f30, (uint32_t)(uintptr_t)self,
                                      tmp.tag, tmp.buf, tmp.len, tmp.cap);
        if ((uint8_t)standard == 0) {
            GAME_VAR(uint8_t, 0x5eceb8) = 0;

            WndClassExRaw wc;
            wc.cbSize = 0x30;
            wc.style = 0;
            wc.lpfnWndProc = 0x567110;
            wc.cbClsExtra = 0;
            wc.cbWndExtra = 0;
            wc.hInstance = hInstance;

            uint32_t icon1 = CALL_STD(GAME_VAR(uint32_t, 0x5da2d8), hInstance, 0x5ecec8);
            uint32_t icon2 = CALL_STD(GAME_VAR(uint32_t, 0x5da2d8), hInstance, 0x5ecec8);
            wc.hIcon = icon1;
            wc.hIconSm = icon2;
            wc.hCursor = CALL_STD(GAME_VAR(uint32_t, 0x5da2dc), 0, 0x7f00);

            uint32_t stock = (self->field04 == 0) ? 4u : 0u;
            wc.hbrBackground = CALL_STD(GAME_VAR(uint32_t, 0x5da020), stock);
            wc.lpszMenuName = 0x5ecebc;

            uint32_t res = CALL_STD(GAME_VAR(uint32_t, 0x5da098), 0, 0x5ecebc, 4);
            if (res != 0) {
                self->hasMenu = 1;
            }

            wc.lpszClassName = (info->strB.buf != 0) ? info->strB.buf : 0x5da40c;

            uint32_t atom = CALL_STD(GAME_VAR(uint32_t, 0x5da2e0),
                                     (uint32_t)(uintptr_t)&wc);
            if ((uint16_t)atom == 0) {
                return 1;
            }
        }
    }

    uint32_t childStyle = (parent != 0) ? 0x40000000u : 0u;

    if (self->mode != 0) {
        int32_t screenW = 0, screenH = 0;
        CALL_CDECL(0x566c70, (uint32_t)(uintptr_t)&screenW,
                   (uint32_t)(uintptr_t)&screenH);

        uint32_t title = (info->strA.buf != 0) ? info->strA.buf : 0x5da40c;
        uint32_t cls = (info->strB.buf != 0) ? info->strB.buf : 0x5da40c;

        uint32_t hwnd = CALL_STD(GAME_VAR(uint32_t, 0x5da2e4),
                                 0, cls, title, 0x90000000u,
                                 0, 0, (uint32_t)screenW, (uint32_t)screenH,
                                 parent, 0, hInstance, 0);
        self->hwnd = hwnd;
    } else {
        Rect32 rect = {0, 0, 0, 0};
        CALL_THIS(0x566e80, (uint32_t)(uintptr_t)self,
                  (uint32_t)(uintptr_t)&rect,
                  (uint32_t)(uintptr_t)info);

        uint32_t title = (info->strA.buf != 0) ? info->strA.buf : 0x5da40c;
        uint32_t cls = (info->strB.buf != 0) ? info->strB.buf : 0x5da40c;
        int32_t w = rect.right - rect.left;
        int32_t h = rect.bottom - rect.top;
        uint32_t style = ((uint32_t)info->style28) | childStyle;

        uint32_t hwnd = CALL_STD(GAME_VAR(uint32_t, 0x5da2e4),
                                 0, cls, title, style,
                                 0x80000000u, 0x80000000u, (uint32_t)w, (uint32_t)h,
                                 parent, 0, hInstance, 0);
        self->hwnd = hwnd;
    }

    if (self->hwnd == 0) {
        return 1;
    }

    if (!(self->mode == 0 && self->width == 0)) {
        if (self->mode == 0 && self->width != 0 && self->height != 0) {
            int32_t screenW = 0, screenH = 0;
            CALL_CDECL(0x566c70, (uint32_t)(uintptr_t)&screenW,
                       (uint32_t)(uintptr_t)&screenH);

            uint32_t dux = (uint32_t)screenW - (uint32_t)self->width;
            uint32_t duy = (uint32_t)screenH - (uint32_t)self->height;
            uint32_t ux = (dux >> 1) | (dux & 0x80000000u);
            uint32_t uy = (duy >> 1) | (duy & 0x80000000u);

            CALL_THIS(0x566c90, (uint32_t)(uintptr_t)self, ux, uy);
        }

        if (self->width != 0 && self->height != 0) {
            CALL_STD(GAME_VAR(uint32_t, 0x5da308), self->hwnd, 5);
        }
    }

    CALL_STD(GAME_VAR(uint32_t, 0x5da2d4), self->hwnd);
    CALL_STD(GAME_VAR(uint32_t, 0x5da2e8), self->hwnd, 0xffffffebu,
             (uint32_t)(uintptr_t)self);

    {
        Str16 tmp;
        Str16 *src = &info->strB;

        tmp.tag = src->tag & 0xffu;
        tmp.buf = 0;
        tmp.len = 0;
        tmp.cap = 0;

        uint32_t limit = GAME_VAR(uint32_t, 0x5da354);
        uint32_t srcLen = src->len;
        uint32_t n = srcLen;
        uint32_t saved = srcLen;
        if (limit < n) {
            n = limit;
            saved = limit;
        }

        if ((uint32_t)(uintptr_t)&tmp == (uint32_t)(uintptr_t)src) {
            if (n != 0) {
                CALL_CDECL(0x5c1d02);
            }
            CALL_THIS(0x404230, (uint32_t)(uintptr_t)&tmp);

            uint32_t rem = tmp.len - n;
            uint32_t count = (rem < limit) ? rem : limit;

            if (count != 0) {
                uint32_t dst = tmp.buf + n;
                uint32_t srcPtr = dst + count;
                uint32_t bytes = rem - count;
                uint32_t newLen;

                CALL_CDECL(0x5c38c0, dst, srcPtr, bytes);
                newLen = tmp.len - count;

                if ((uint8_t)CALL_THIS(0x402980, (uint32_t)(uintptr_t)&tmp,
                                       newLen, 0) != 0) {
                    CALL_THIS(0x402960, (uint32_t)(uintptr_t)&tmp, newLen);
                }
            }
            CALL_THIS(0x412bb0, (uint32_t)(uintptr_t)&tmp, 0, 0);
        } else {
            if (n != 0 && n == srcLen) {
                uint32_t data = (src->buf != 0) ? src->buf : 0x5da40c;
                if (*(uint8_t *)(uintptr_t)(data - 1) < 0xfe) {
                    CALL_THIS(0x402850, (uint32_t)(uintptr_t)&tmp, 1);

                    data = (src->buf != 0) ? src->buf : 0x5da40c;
                    tmp.buf = data;
                    tmp.len = src->len;
                    tmp.cap = src->cap;
                    ++(*(uint8_t *)(uintptr_t)(data - 1));
                    goto temp_assigned;
                }
            }

            if ((uint8_t)CALL_THIS(0x402980, (uint32_t)(uintptr_t)&tmp, n, 1) != 0) {
                uint32_t data = (src->buf != 0) ? src->buf : 0x5da40c;
                uint8_t *dstp = (uint8_t *)(uintptr_t)tmp.buf;
                uint8_t *srcp = (uint8_t *)(uintptr_t)data;
                uint32_t i;

                for (i = 0; i < n; ++i) {
                    dstp[i] = srcp[i];
                }
                tmp.len = saved;
                dstp[saved] = 0;
            }
        }

temp_assigned:
        uint32_t standard2 = CALL_THIS(0x566f30, (uint32_t)(uintptr_t)self,
                                       tmp.tag, tmp.buf, tmp.len, tmp.cap);
        if ((uint8_t)standard2 != 0) {
            uint32_t old = CALL_STD(GAME_VAR(uint32_t, 0x5da2e8),
                                    self->hwnd, 0xfffffffcu, 0x567110);
            self->oldProc = old;
        } else {
            self->oldProc = 0;
        }
    }

    CALL_THIS(0x567300, (uint32_t)(uintptr_t)&self->list,
              (uint32_t)(uintptr_t)self);
    return 0;
}
