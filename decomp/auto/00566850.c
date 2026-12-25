#include "../decomp.h"

/* creates and registers the game window, then hooks its window procedure */
typedef struct Str16 {
    uint32_t tag; /* 0x00  only the first byte is ever used, like the allocator byte of String */
    uint32_t buf; /* 0x04 */
    uint32_t len; /* 0x08 */
    uint32_t cap; /* 0x0c */
} Str16;
_Static_assert(offsetof(Str16, buf) == 4 && offsetof(Str16, len) == 8 && offsetof(Str16, cap) == 0xc, "Str16");

typedef struct WinInfo {
    Str16 title;      /* 0x00  text for the title bar */
    Str16 class_name; /* 0x10  name of the window class */
    int32_t width;    /* 0x20 */
    int32_t height;   /* 0x24 */
    int32_t style;    /* 0x28 */
} WinInfo;
_Static_assert(offsetof(WinInfo, class_name) == 0x10 && offsetof(WinInfo, width) == 0x20 &&
               offsetof(WinInfo, height) == 0x24 && offsetof(WinInfo, style) == 0x28, "WinInfo");

typedef struct WinObj {
    uint32_t pad00;     /* 0x00 */
    uint32_t field04;   /* 0x04 */
    uint32_t hwnd;      /* 0x08 */
    uint8_t fullscreen; /* 0x0c */
    uint8_t pad0d[3];
    Str16 title;        /* 0x10 */
    Str16 class_name;   /* 0x20 */
    int32_t width;      /* 0x30 */
    int32_t height;     /* 0x34 */
    int32_t style;      /* 0x38 */
    uint8_t handlers;   /* 0x3c */
    uint8_t pad3d[0x29];
    uint8_t has_menu;   /* 0x66 */
    uint8_t pad67;
    uint32_t old_proc;  /* 0x68  the previous window procedure */
} WinObj;
_Static_assert(offsetof(WinObj, field04) == 4 && offsetof(WinObj, hwnd) == 8 &&
               offsetof(WinObj, fullscreen) == 0xc && offsetof(WinObj, title) == 0x10 &&
               offsetof(WinObj, class_name) == 0x20 && offsetof(WinObj, width) == 0x30 &&
               offsetof(WinObj, height) == 0x34 && offsetof(WinObj, handlers) == 0x3c &&
               offsetof(WinObj, has_menu) == 0x66 && offsetof(WinObj, old_proc) == 0x68, "WinObj");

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

GAME_FN(0x566850, THISCALL, uint32_t, Window_Create,
        (uint8_t *selfRaw, uint8_t *infoRaw, uint32_t parent)) {
    WinObj *self = (WinObj *)selfRaw;
    WinInfo *info = (WinInfo *)infoRaw;
    uint32_t hInstance = WinApp_Instance;
    uint32_t lim;

    self->fullscreen = Window_Fullscreen;

    lim = String_NoPosition;
    CALL(String_AssignSub, (uint32_t)(uintptr_t)&self->title,
              (uint32_t)(uintptr_t)&info->title, 0, lim);

    lim = String_NoPosition;
    CALL(String_AssignSub, (uint32_t)(uintptr_t)&self->class_name,
              (uint32_t)(uintptr_t)&info->class_name, 0, lim);

    self->width = info->width;
    self->height = info->height;
    self->style = info->style;

    if (Window_NeedsClass != 0) {
        Str16 tmp;
        *(uint8_t *)&tmp = (uint8_t)info->class_name.tag;   /* the rest stays unset */

        CALL(String_Tidy, (uint32_t)(uintptr_t)&tmp, 0);
        lim = String_NoPosition;
        CALL(String_AssignSub, (uint32_t)(uintptr_t)&tmp,
                  (uint32_t)(uintptr_t)&info->class_name, 0, lim);

        uint32_t standard = CALL_THIS(AT_WndClass_IsStandard, (uint32_t)(uintptr_t)self,
                                      tmp.tag, tmp.buf, tmp.len, tmp.cap);
        if ((uint8_t)standard == 0) {
            Window_NeedsClass = 0;

            WndClassExRaw wc;
            wc.cbSize = 0x30;
            wc.style = 0;
            wc.lpfnWndProc = AT_WndProc_Dispatch;
            wc.cbClsExtra = 0;
            wc.cbWndExtra = 0;
            wc.hInstance = hInstance;

            uint32_t icon1 = WIN32(LoadIconA, hInstance, STR(0x5ecec8, "MAIN"));
            uint32_t icon2 = WIN32(LoadIconA, hInstance, STR(0x5ecec8, "MAIN"));
            wc.hIcon = icon1;
            wc.hIconSm = icon2;
            wc.hCursor = WIN32(LoadCursorA, 0, 0x7f00); /* IDC_ARROW */

            uint32_t stock = (self->field04 == 0) ? 4u : 0u;
            wc.hbrBackground = WIN32(GetStockObject, stock);
            wc.lpszMenuName = STR(0x5ecebc, "IDR_MENU");

            uint32_t res = WIN32(FindResourceA, 0, STR(0x5ecebc, "IDR_MENU"), 4);
            if (res != 0) {
                self->has_menu = 1;
            }

            wc.lpszClassName = (info->class_name.buf != 0) ? info->class_name.buf : ADDR(String_Empty);

            uint32_t atom = WIN32(RegisterClassExA,
                                     (uint32_t)(uintptr_t)&wc);
            if ((uint16_t)atom == 0) {
                return 1;
            }
        }
    }

    uint32_t child_style = (parent != 0) ? 0x40000000u : 0u; /* WS_CHILD */

    if (self->fullscreen != 0) {
        uint32_t screen_width;
        CALL(Screen_GetSize, &screen_width, &infoRaw);   /* the height goes into info's slot */
        uint32_t screen_height = (uint32_t)infoRaw;

        uint32_t title = (info->title.buf != 0) ? info->title.buf : ADDR(String_Empty);
        uint32_t class_name = (info->class_name.buf != 0) ? info->class_name.buf : ADDR(String_Empty);

        uint32_t hwnd = WIN32(CreateWindowExA,
                                 0, class_name, title, 0x90000000u, /* WS_POPUP | WS_VISIBLE */
                                 0, 0, screen_width, screen_height,
                                 parent, 0, hInstance, 0);
        self->hwnd = hwnd;
    } else {
        Rect32 rect;
        CALL(Window_AdjustRect, (uint32_t)(uintptr_t)self,
                  (uint32_t)(uintptr_t)&rect,
                  (uint32_t)(uintptr_t)info);

        uint32_t title = (info->title.buf != 0) ? info->title.buf : ADDR(String_Empty);
        uint32_t class_name = (info->class_name.buf != 0) ? info->class_name.buf : ADDR(String_Empty);
        int32_t width = rect.right - rect.left;
        int32_t height = rect.bottom - rect.top;
        uint32_t style = ((uint32_t)info->style) | child_style;

        uint32_t hwnd = WIN32(CreateWindowExA,
                                 0, class_name, title, style,
                                 0x80000000u, 0x80000000u, /* CW_USEDEFAULT */
                                 (uint32_t)width, (uint32_t)height,
                                 parent, 0, hInstance, 0);
        self->hwnd = hwnd;
    }

    if (self->hwnd == 0) {
        return 1;
    }

    if (!(self->fullscreen == 0 && self->width == 0)) {
        if (self->fullscreen == 0 && self->width != 0 && self->height != 0) {
            CALL(Screen_GetSize, &parent, &infoRaw);   /* both arguments' slots are reused */

            int32_t center_x = (int32_t)(parent - (uint32_t)self->width) >> 1;
            int32_t center_y = (int32_t)((uint32_t)infoRaw - (uint32_t)self->height) >> 1;

            CALL(Window_SetPos, (uint32_t)(uintptr_t)self, center_x, center_y);
        }

        if (self->width != 0 && self->height != 0) {
            WIN32(ShowWindow, self->hwnd, 5); /* SW_SHOW */
        }
    }

    WIN32(SetFocus, self->hwnd);
    WIN32(SetWindowLongA, self->hwnd, 0xffffffebu, /* GWL_USERDATA */
             (uint32_t)(uintptr_t)self);

    {
        Str16 tmp;
        Str16 *src = &info->class_name;

        *(uint8_t *)&tmp = (uint8_t)src->tag; /* the rest of tag stays unset */
        tmp.buf = 0;
        tmp.len = 0;
        tmp.cap = 0;

        uint32_t limit = String_NoPosition;
        uint32_t src_len = src->len;
        uint32_t n = src_len;
        uint32_t copied = src_len;
        if (limit < n) {
            n = limit;
            copied = limit;
        }

        if ((uint32_t)(uintptr_t)&tmp == (uint32_t)(uintptr_t)src) {
            if (n != 0) {
                CALL(String_ThrowOutOfRange);
            }
            CALL(Str_Unshare, (uint32_t)(uintptr_t)&tmp);

            uint32_t rest = tmp.len - n;
            uint32_t count = (rest < limit) ? rest : limit;

            if (count != 0) {
                uint32_t dst = tmp.buf + n;
                uint32_t from = dst + count;
                uint32_t bytes = rest - count;
                uint32_t new_len;

                CALL(Mem_MoveBytes, dst, from, bytes);
                new_len = tmp.len - count;

                if ((uint8_t)CALL(String_Reserve, (uint32_t)(uintptr_t)&tmp,
                                       new_len, 0) != 0) {
                    CALL(String_SetLength, (uint32_t)(uintptr_t)&tmp, new_len);
                }
            }
            CALL(String_Erase, (uint32_t)(uintptr_t)&tmp, 0, 0);
        } else {
            if (n != 0 && n == src_len) {
                uint32_t data = (src->buf != 0) ? src->buf : ADDR(String_Empty);
                if (*(uint8_t *)(uintptr_t)(data - 1) < 0xfe) {
                    /* the source's buffer is shared: take a reference to it */
                    CALL(String_Tidy, (uint32_t)(uintptr_t)&tmp, 1);

                    data = (src->buf != 0) ? src->buf : ADDR(String_Empty);
                    tmp.buf = data;
                    tmp.len = src->len;
                    tmp.cap = src->cap;
                    ++(*(uint8_t *)(uintptr_t)(data - 1));
                    goto shared;
                }
            }

            if ((uint8_t)CALL(String_Reserve, (uint32_t)(uintptr_t)&tmp, n, 1) != 0) {
                uint32_t data = (src->buf != 0) ? src->buf : ADDR(String_Empty);
                uint8_t *dst = (uint8_t *)(uintptr_t)tmp.buf;
                uint8_t *from = (uint8_t *)(uintptr_t)data;
                uint32_t i;

                for (i = 0; i < n; ++i) {
                    dst[i] = from[i];
                }
                tmp.len = copied;
                dst[copied] = 0;
            }
        }

shared:
        uint32_t standard = CALL_THIS(AT_WndClass_IsStandard, (uint32_t)(uintptr_t)self,
                                       tmp.tag, tmp.buf, tmp.len, tmp.cap);
        if ((uint8_t)standard != 0) {
            uint32_t old = WIN32(SetWindowLongA,
                                    self->hwnd, 0xfffffffcu, AT_WndProc_Dispatch); /* GWL_WNDPROC */
            self->old_proc = old;
        } else {
            self->old_proc = 0;
        }
    }

    CALL(WindowHandlers_Add, (uint32_t)(uintptr_t)&self->handlers,
              (uint32_t)(uintptr_t)self);
    return 0;
}
