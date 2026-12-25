/* Font settings */
#include "../types/font.h"

GAME_EMPTY_INIT(0x5448e0, Font_StaticInit1)
GAME_EMPTY_INIT(0x544910, Font_StaticInit2)

/* constructor: empties the two strings, sets vtable Font_Vtable, and applies default settings */
GAME_FN(0x544940, THISCALL, uint32_t, Font_Construct, (Font *self)) {
    uint8_t pad = ORIG_STACK(uint8_t, 0xb);
    self->text.alloc = pad;
    String_Reset(&self->text);
    self->face.alloc = pad;
    String_Reset(&self->face);
    self->unknown_00 = ADDR(Font_Vtable);
    CALL(Font_SetHeight, self, 0x10);
    CALL(Font_SetLineHeight, self, 0x14);
    CALL(Font_SetFaceByIndex, self, 0);
    CALL(Font_SetColor, self, 0xffffff);
    CALL(Font_SetShadowColor, self, 0x808080);
    CALL(Font_SetBackColor, self, 0xffffffff);
    CALL(Font_SetQuality, self, 2);
    CALL(Font_SetWeight, self, 0x12c);
    CALL(Font_SetItalic, self, 0);
    CALL(Font_SetUnderline, self, 0);
    CALL(Font_SetStrikeout, self, 0);
    CALL(Font_SetOffset, self, 2, 2);
    return (uint32_t)(uintptr_t)self;
}

GAME_DELETE(0x544a20, Font_Delete, Font_Destruct)

/* sets the vtable, releases the two refcounted string buffers and clears them */
GAME_FN(0x544a40, THISCALL, void, Font_Destruct, (Font *self)) {
    char *text;
    uint8_t *users;
    uint8_t count;

    self->unknown_00 = ADDR(Font_Vtable);

    text = self->face.text;
    if (text != NULL) {
        users = (uint8_t *)text - 1;
        count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
    String_Reset(&self->face);

    text = self->text.text;
    if (text != NULL) {
        users = (uint8_t *)text - 1;
        count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
    String_Reset(&self->text);
}

/* Swaps the values 3 and 4 before storing. */
GAME_FN(0x544ac0, THISCALL, void, Font_SetQuality, (Font *self, uint32_t mode)) {
    switch (mode) {
    case 0:
    case 1:
    case 2:
        self->quality = mode;
        break;
    case 3:
        self->quality = 4;
        break;
    case 4:
        self->quality = 3;
        break;
    }
}

/* Sets the line height to match. */
GAME_FN(0x544b20, THISCALL, void, Font_SetHeight, (Font *self, uint32_t value)) {
    self->height = value;
    self->line_height = value;
}

GAME_FN(0x544b30, THISCALL, uint32_t, Font_SetColor, (Font *self, uint32_t value)) {
    self->color2 = value;
    return value;
}

GAME_FN(0x544b40, THISCALL, uint32_t, Font_SetShadowColor, (Font *self, uint32_t value)) {
    self->color1 = value;
    return value;
}

/* stores the background color */
GAME_FN(0x544b50, THISCALL, void, Font_SetBackColor, (Font *self, uint32_t value)) {
    self->back_color = value;
}

/* stores the line height */
GAME_FN(0x544b60, THISCALL, void, Font_SetLineHeight, (Font *self, uint32_t value)) {
    self->line_height = value;
}

/* stores the font weight */
GAME_FN(0x544b70, THISCALL, void, Font_SetWeight, (Font *self, uint32_t value)) {
    self->weight = value;
}

/* Sets up a font on the sub-object at this+0x28 from a font-id (0..5, else default name) */
GAME_FN(0x544b80, THISCALL, void, Font_SetFaceByIndex, (uint32_t self, uint32_t idx)) {
    uint32_t obj[4];
    uint32_t sub = self + 0x28;
    const char *s;
    uint32_t len;
    uint32_t i;
    uint32_t r;
    char *p;

    FIELD(uint8_t, obj, 0) = (uint8_t)idx;
    CALL(String_Tidy, (uint32_t)obj, 0);

    switch (idx) {
    case 0: s = (const char *)STR(0x5ecb04, "Courier New"); break;
    case 1: s = (const char *)STR(0x5ecafc, "Arial"); break;
    case 2: s = (const char *)ADDR(Font_FaceMSName); break;
    case 3: s = (const char *)ADDR(Font_MSGothicFaceName); break;
    case 4: s = (const char *)STR(0x5ecad0, "MS Mincho"); break;
    case 5: s = (const char *)STR(0x5ecac4, "MS PMincho"); break;
    default: s = (const char *)ADDR(String_Blank); break;
    }
    len = 0;
    while (s[len] != 0) len++;

    r = CALL(String_Reserve, (uint32_t)obj, len, 1) & 0xff;
    if (r != 0) {
        char *dst = (char *)obj[1];
        for (i = 0; i < len; i++) dst[i] = s[i];
        CALL(String_SetLength, (uint32_t)obj, len);
    }

    p = (char *)obj[1];
    if (p == 0) p = (char *)ADDR(String_Empty);
    r = CALL(String_CompareSub, sub, 0, FIELD(uint32_t, sub, 8), (uint32_t)p, obj[2]);
    if (r == 0) {
        CALL(String_Tidy, (uint32_t)obj, 1);
    } else {
        char *q;
        CALL(String_AssignSub, sub, (uint32_t)obj, 0, String_NoPosition);
        q = (char *)obj[1];
        if (q != 0) {
            uint8_t c = (uint8_t)q[-1];
            if (c == 0 || c == 0xff) {
                CALL(Mem_Free, (uint32_t)(q - 1));
            } else {
                q[-1] = (char)(c - 1);
            }
        }
    }
}

/* assigns the font's face name, the ref-counted string at font+0x28, from another string object */
GAME_FN(0x544e00, THISCALL, void, Font_SetFace, (Font *font, String *source)) {
    String *self = &font->face;

    uint32_t sourceLen = source->length;
    uint8_t *sourceText = (uint8_t *)source->text;
    uint8_t *sourceName = sourceText ? sourceText : (uint8_t *)ADDR(String_Empty);
    uint32_t selfLen = self->length;
    uint8_t *selfText = (uint8_t *)self->text;

    /* nothing to do when the text is already the same */
    uint32_t common = selfLen < sourceLen ? selfLen : sourceLen;
    int order = 0;
    for (uint32_t i = 0; i < common; i++) {
        uint8_t a = selfText[i];
        uint8_t b = sourceName[i];
        if (a != b) {
            order = a < b ? -1 : 1;
            break;
        }
    }

    if (order == 0 && selfLen == sourceLen) {
        return;
    }

    uint32_t noPos = String_NoPosition;
    uint32_t count = sourceLen;
    if (noPos < count) count = noPos;

    if (self == source) {
        /* assigning from itself: keep the first count characters and drop the rest */
        if (self->length < count) {
            CALL(String_ThrowOutOfRange);
        }
        CALL(Str_Unshare, self);
        uint32_t left = self->length - count;
        uint32_t move = left < noPos ? left : noPos;
        if (move != 0) {
            uint8_t *text = (uint8_t *)self->text;
            uint32_t tail = left - move;
            CALL(Mem_MoveBytes, text + count, text + count + move, tail);
            uint32_t newLen = self->length - move;
            if ((CALL(String_Reserve, self, newLen, 0) & 0xff) != 0) {
                CALL(String_SetLength, self, newLen);
            }
        }
        CALL(Str_Unshare, self);
        return;
    }

    if (count != 0 && count == sourceLen) {
        uint8_t *sharedText = sourceText ? sourceText : (uint8_t *)ADDR(String_Empty);
        if (sharedText[-1] < 0xfe) {
            /* the source text can be shared: let go of ours and take over its pointer */
            uint8_t *oldText = (uint8_t *)self->text;
            if (oldText != 0) {
                uint8_t refs = oldText[-1];
                if (refs == 0 || refs == 0xff) {
                    CALL(Mem_Free, oldText - 1);
                } else {
                    oldText[-1] = (uint8_t)(refs - 1);
                }
            }
            self->text = NULL;
            self->length = 0;
            self->room = 0;
            uint8_t *shared = (uint8_t *)source->text;
            if (shared == 0) shared = (uint8_t *)ADDR(String_Empty);
            self->text = (char *)shared;
            self->length = source->length;
            self->room = source->room;
            shared[-1] = (uint8_t)(shared[-1] + 1);
            return;
        }
    }

    if ((CALL(String_Reserve, self, count, 1) & 0xff) != 0) {
        uint8_t *src = (uint8_t *)source->text;
        if (src == 0) src = (uint8_t *)ADDR(String_Empty);
        uint8_t *dst = (uint8_t *)self->text;
        uint32_t words = count >> 2;
        for (uint32_t i = 0; i < words; i++) {
            *(uint32_t *)(dst + i * 4) = *(uint32_t *)(src + i * 4);
        }
        uint32_t copied = words * 4;
        uint32_t tail = count & 3;
        for (uint32_t i = 0; i < tail; i++) {
            dst[copied + i] = src[copied + i];
        }
        CALL(String_SetLength, self, count);
    }
}

/* Creates the object's font, draws up to two colored text passes, then restores and deletes the font. */
GAME_FN(0x545200, THISCALL, void, Font_DrawText,
        (Font *self, uint32_t hdc, int32_t x, int32_t y)) {
    const char *face;
    uint32_t hfont;
    uint32_t old_font;
    uint8_t first_pending;

    if (self->text.length == 0)
        return;

    face = self->face.text;
    if (face == NULL)
        face = (const char *)ADDR(String_Empty);

    hfont = WIN32(CreateFontA,
        self->height, 0, 0, 0, self->weight,
        (uint32_t)self->italic, (uint32_t)self->underline, (uint32_t)self->strikeout,
        1u, 0u, 0u, self->quality, 0u, face);
    if (hfont == 0)
        return;

    old_font = WIN32(SelectObject, hdc, hfont);
    first_pending = 1;

    if (self->color1 != 0xffffffffu) {
        uint32_t color = self->color1;
        int32_t ybase = self->offset_y;
        int32_t xbase = self->offset_x;
        int32_t draw_y;
        int32_t draw_x;

        WIN32(SetTextColor, hdc, color);

        if (self->back_color == 0xffffffffu) {
            WIN32(SetBkMode, hdc, 1u);
        } else {
            WIN32(SetBkMode, hdc, 2u);
            WIN32(SetBkColor, hdc, self->back_color);
        }

        first_pending = 0;
        draw_y = (int32_t)((uint32_t)ybase + (uint32_t)y);
        draw_x = (int32_t)((uint32_t)xbase + (uint32_t)x);
        CALL(Font_DrawLines, self, hdc, draw_x, draw_y, (uint32_t)&self->text);
    }

    if (self->color2 != 0xffffffffu) {
        uint32_t back_color = self->back_color;

        if (first_pending) {
            if (back_color == 0xffffffffu) {
                WIN32(SetBkMode, hdc, 1u);
            } else {
                WIN32(SetBkMode, hdc, 2u);
                WIN32(SetBkColor, hdc, back_color);
            }
        } else if (back_color != 0xffffffffu) {
            WIN32(SetBkMode, hdc, 1u);
        }

        WIN32(SetTextColor, hdc, self->color2);
        CALL(Font_DrawLines, self, hdc, x, y, (uint32_t)&self->text);
    }

    WIN32(SelectObject, hdc, old_font);
    WIN32(DeleteObject, hfont);
}

/* measures the wrapped ANSI text using the configured font and returns the required width and height */
GAME_FN(0x545350, THISCALL, uint32_t, Font_Measure,
        (Font *self, uint32_t *outWidth, uint32_t *outHeight)) {
    uint8_t narrow[256];
    uint16_t wide[256];
    int32_t extent[2];
    const uint8_t *src;
    uint8_t *dst;
    int32_t maxWidth;
    int32_t adj;
    uint32_t totalHeight;
    uint32_t font, hdc, oldObj;
    uint32_t len;

    *outWidth = 0;
    *outHeight = 0;
    if (self->text.length == 0) {
        return 1;
    }

    font = WIN32(CreateFontA,
        self->height,
        0, 0, 0,
        self->weight,
        self->italic,
        self->underline,
        self->strikeout,
        1, 0, 0,
        self->quality,
        0,
        String_Text(&self->face));
    if (font == 0) {
        return 1;
    }

    hdc = WIN32(CreateCompatibleDC, 0);
    oldObj = WIN32(SelectObject, hdc, font);

    src = (const uint8_t *)String_Text(&self->text);
    dst = narrow;
    maxWidth = 0;
    totalHeight = 0;

    for (;;) {
        uint8_t ch = *src++;
        *dst = ch;
        if (ch == 0x0a) {
            *dst = 0;
            CALL(String_MbstowcsThreadSafe, (uint32_t)wide, (uint32_t)narrow, 0x100);
            len = (uint32_t)CALL(WideStr_Len, (uint32_t)wide);
            WIN32(GetTextExtentPoint32W, hdc, (uint32_t)wide, len, (uint32_t)extent);

            totalHeight += self->line_height;
            if (self->italic != 0) {
                adj = self->height / 4;
                extent[0] = (int32_t)((uint32_t)extent[0] + (uint32_t)adj);
            }
            if (maxWidth < extent[0]) {
                maxWidth = extent[0];
            }
            dst = narrow;
        } else if (ch == 0) {
            break;
        } else {
            dst++;
        }
    }

    CALL(String_MbstowcsThreadSafe, (uint32_t)wide, (uint32_t)narrow, 0x100);
    len = (uint32_t)CALL(WideStr_Len, (uint32_t)wide);
    WIN32(GetTextExtentPoint32W, hdc, (uint32_t)wide, len, (uint32_t)extent);

    totalHeight += (uint32_t)extent[1];
    if (self->italic != 0) {
        adj = self->height / 4;
        extent[0] = (int32_t)((uint32_t)extent[0] + (uint32_t)adj);
    }
    if (maxWidth < extent[0]) {
        maxWidth = extent[0];
    }

    *outWidth = (uint32_t)maxWidth + 4u;
    *outHeight = totalHeight + 3u;

    WIN32(SelectObject, hdc, oldObj);
    WIN32(DeleteObject, font);
    WIN32(DeleteDC, hdc);

    return 0;
}

/* Draws each line of the text, one line height apart. */
GAME_FN(0x545570, THISCALL, void, Font_DrawLines, (Font *self, uint32_t hdc, int32_t x, int32_t y, uint32_t arg)) {
    char buf[256];
    uint16_t wbuf[256];
    const char *src;
    char *dst;
    int32_t len;

    if (self->text.length == 0) {
        return;
    }
    src = (const char *)ADDR(String_Empty);
    if (FIELD(uint32_t, arg, 4) != 0) {
        src = (const char *)FIELD(uint32_t, arg, 4);
    }
    dst = buf;
    for (;;) {
        char c = *src++;
        *dst = c;
        if (c == '\n') {
            *dst = 0;
            CALL(String_MbstowcsThreadSafe, wbuf, buf, 0x100);
            len = (int32_t)CALL(WideStr_Len, wbuf);
            WIN32(TextOutW, hdc, x, y, wbuf, len);
            y += self->line_height;
            dst = buf;
        } else if (c == 0) {
            break;
        } else {
            dst++;
        }
    }
    CALL(String_MbstowcsThreadSafe, wbuf, buf, 0x100);
    len = (int32_t)CALL(WideStr_Len, wbuf);
    WIN32(TextOutW, hdc, x, y, wbuf, len);
}
