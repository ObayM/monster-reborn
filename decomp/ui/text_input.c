/* One line text input box */
#include "../types/font.h"
#include "../types/keys.h"
#include "../types/surface.h"
#include "../types/text_input.h"

GAME_EMPTY_INIT(0x44e1d0, TextInput_StaticInit)

/* constructor: clears the fields, builds the sprite and the key bindings, sets 800x600 and appends one zero to cursor_x */
GAME_FN(0x44e200, THISCALL, uint8_t *, TextInput_Construct, (TextInput *self)) {
    Vector *cursor_x = &self->cursor_x;
    uint32_t fill;
    uint32_t *insert;

    uint8_t empty_alloc = ORIG_STACK(uint8_t, 0x13);
    self->active = 0;
    self->text.alloc = empty_alloc;
    self->text.text = NULL;
    self->text.length = 0;
    self->text.room = 0;
    self->cursor = 0;
    self->blink = 0;
    cursor_x->alloc = empty_alloc;
    cursor_x->first = NULL;
    cursor_x->last = NULL;
    cursor_x->end = NULL;

    CALL(TextSprite_Init, self->sprite);
    CALL(TextKeys_Construct, self->keyboard);

    self->x = 0;
    self->color = 0xffffff;
    fill = 0;
    self->y = 0;
    self->width = 800;
    self->height = 600;

    insert = (uint32_t *)cursor_x->last;
    int32_t spare = (int32_t)((uint32_t)cursor_x->end - (uint32_t)insert) >> 2;
    if ((uint32_t)spare >= 1) {
        CALL(Vector_CopyDwordsTo, insert, cursor_x->last, insert + 1);
        uint32_t *at = (uint32_t *)cursor_x->last;
        uint32_t count = 1u - (uint32_t)((int32_t)((uint32_t)at - (uint32_t)insert) >> 2);
        CALL(Vector_FillDwords, at, count, &fill);
        uint32_t *stop = (uint32_t *)cursor_x->last;
        for (uint32_t *p = insert; p != stop; p++)
            *p = fill;
        cursor_x->last = (uint8_t *)((uint32_t)cursor_x->last + 4);
    } else {
        uint32_t grow;
        if (cursor_x->first == NULL) {
            grow = 1;
        } else {
            uint32_t size = (uint32_t)((int32_t)((uint32_t)cursor_x->last - (uint32_t)cursor_x->first) >> 2);
            grow = size;
            if (!(size > 1u))
                grow = 1;
        }

        uint32_t old_size = (uint32_t)CALL(Vector_Size, cursor_x);
        uint32_t room = old_size + grow;
        uint32_t bytes = (((int32_t)room < 0) ? 0u : room) << 2;
        uint32_t *buffer = (uint32_t *)CALL(Mem_Alloc, bytes);

        uint32_t *mid = (uint32_t *)CALL(Vector_CopyDwordsTo, cursor_x->first, insert, buffer);
        CALL(Vector_FillDwords, mid, 1, &fill);
        CALL(Vector_CopyDwordsTo, insert, cursor_x->last, mid + 1);

        CALL(Vector8_DestroyNothing, cursor_x->first, cursor_x->last);
        CALL(Mem_Free, cursor_x->first);

        cursor_x->end = (uint8_t *)((uint32_t)buffer + room * 4);
        uint32_t new_size = (uint32_t)CALL(Vector_Size, cursor_x);
        cursor_x->last = (uint8_t *)((uint32_t)buffer + new_size * 4 + 4);
        cursor_x->first = (uint8_t *)buffer;
    }
    return (uint8_t *)self;
}

/* Sets the input text and rebuilds the cursor position of every character. */
GAME_FN(0x44e420, THISCALL, void, TextInput_SetText, (TextInput *self, String *arg)) {
    uint8_t *empty = (uint8_t *)&String_Empty;

    uint32_t face_id = CALL(Language_AdjustId, 0);
    CALL(Font_SetFaceByIndex, self->font, face_id);
    CALL(Font_SetHeight, (Font *)self->font, 0xe);
    CALL(Font_SetShadowColor, (Font *)self->font, 0xffffffff);
    CALL(Font_SetColor, (Font *)self->font, self->color);

    /* These strings start with stack contents the function never initialized, including the first word's padding. */
    String s1;
    FIELD(uint32_t, &s1, 0) = ORIG_STACK(uint32_t, 0x2c);
    s1.text = (char *)(uintptr_t)ORIG_STACK(uint32_t, 0x30);
    s1.length = ORIG_STACK(uint32_t, 0x34);
    s1.room = ORIG_STACK(uint32_t, 0x38);
    s1.alloc = (uint8_t)(uintptr_t)arg;

    String s2;
    FIELD(uint32_t, &s2, 0) = ORIG_STACK(uint32_t, 0x3c);
    s2.text = (char *)(uintptr_t)ORIG_STACK(uint32_t, 0x40);
    s2.length = ORIG_STACK(uint32_t, 0x44);
    s2.room = ORIG_STACK(uint32_t, 0x48);

    uint32_t measure_width = ORIG_STACK(uint32_t, 0x20);
    uint32_t measure_height = ORIG_STACK(uint32_t, 0x28);
    uint32_t append_char = ORIG_STACK(uint32_t, 0x1c);

    CALL(String_Tidy, &s1, 0);
    CALL(Vector_EraseTail32, &self->cursor_x, self->cursor_x.first, self->cursor_x.last);

    uint32_t index = 0;
    CALL(Vector_InsertN32, &self->cursor_x, self->cursor_x.last, 1, &index);
    index = 0;

    uint32_t length = arg->length;
    if ((int32_t)length > 0) {
        do {
            uint8_t *src;
            if (length < index || arg->text == NULL) {
                src = empty;
            } else {
                CALL(String_Freeze, arg);
                src = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)arg->text + index);
            }

            append_char = (append_char & 0xffffff00) | (uint32_t)*src;
            CALL(String_AppendFill, &s1, 1, append_char);

            uint8_t *built = s1.text ? (uint8_t *)s1.text : empty;

            s2.alloc = (uint8_t)(uintptr_t)arg;
            CALL(String_Tidy, &s2, 0);

            uint32_t built_len = 0;
            while (built[built_len] != 0) {
                built_len++;
            }

            uint32_t reserved = CALL(String_Reserve, &s2, built_len, 1);
            if ((reserved & 0xff) != 0) {
                uint8_t *dst = (uint8_t *)s2.text;
                uint32_t dwords = built_len >> 2;
                uint32_t i = 0;
                for (; i < dwords; i++) {
                    ((uint32_t *)dst)[i] = ((uint32_t *)built)[i];
                }
                i <<= 2;
                while (i < built_len) {
                    dst[i] = built[i];
                    i++;
                }
                CALL(String_SetLength, &s2, built_len);
            }

            CALL(String_Assign, self->font, &s2);
            CALL(String_Tidy, &s2, 1);
            CALL(Font_Measure, (Font *)self->font, &measure_width, &measure_height);

            uint32_t scan_len = s1.length;
            uint8_t *scan = (uint8_t *)s1.text;
            uint32_t scan_index = 0;
            uint32_t words = 0;
            uint8_t in_space = 0;

            while ((int32_t)scan_index < (int32_t)scan_len) {
                uint8_t *p;

                if (in_space) {
                    if (scan_len < scan_index || scan == NULL) {
                        p = empty;
                    } else {
                        uint8_t prev = scan[-1];
                        if (prev != 0 && prev != 0xff) {
                            CALL(String_Reserve, &s1, scan_len, 0);
                            scan_len = s1.length;
                            scan = (uint8_t *)s1.text;
                        }
                        if (scan != NULL) {
                            scan[-1] = 0xff;
                            scan_len = s1.length;
                            scan = (uint8_t *)s1.text;
                        }
                        p = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)scan + scan_index);
                    }

                    if (*p != 0x20) {
                        words++;
                        in_space = 0;
                    }
                } else {
                    if (scan_len < scan_index || scan == NULL) {
                        p = empty;
                    } else {
                        CALL(String_Freeze, &s1);
                        scan = (uint8_t *)s1.text;
                        scan_len = s1.length;
                        p = (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)scan + scan_index);
                    }

                    if (*p == 0x20) {
                        in_space = 1;
                    }
                }

                scan_index++;
            }

            uint32_t position = measure_width - words - 5;
            CALL(Vector_InsertN32, &self->cursor_x, self->cursor_x.last, 1, &position);

            index++;
            length = arg->length;
        } while ((int32_t)index < (int32_t)length);
    }

    CALL(String_AssignSub, &self->text, arg, 0, String_NoPosition);
    CALL(String_Assign, self->font, arg);
    CALL(TextSprite_Draw, self->sprite);

    if (s1.text != NULL) {
        uint8_t users = ((uint8_t *)s1.text)[-1];
        if (users != 0 && users != 0xff) {
            ((uint8_t *)s1.text)[-1] = (uint8_t)(users - 1);
            return;
        }
        CALL(Mem_Free, (uint8_t *)s1.text - 1);
    }
}

/* Inserts one character at pos into the input text, then refreshes the box and moves the cursor on. */
GAME_FN(0x44e6f0, THISCALL, void, TextInput_InsertChar, (TextInput *self, uint32_t ch, int32_t pos))
{
    uint32_t length;
    uint32_t new_length;
    uint8_t *buf;

    if (pos < 0) {
        pos = (int32_t)self->text.length;
    }
    if (pos > (int32_t)self->text.length) {
        return;
    }
    if (self->text.length < (uint32_t)pos) {
        CALL(String_ThrowOutOfRange);
    }

    length = self->text.length;
    if ((uint32_t)(String_NoPosition - length) <= 1u) {
        CALL(String_ThrowLengthError);
    }

    new_length = self->text.length + 1;
    if (new_length > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }

    buf = (uint8_t *)self->text.text;
    if (buf != NULL && buf[-1] != 0 && buf[-1] != 0xff) {
        /* The refcount byte in front of a shared buffer makes this string copy-on-write. */
        if (new_length == 0) {
            uint8_t refs = buf[-1];
            buf[-1] = (uint8_t)(refs - 1);
            CALL(String_Tidy, &self->text, new_length);
            goto done;
        }
        CALL(String_Grow, &self->text, new_length);
    } else {
        if (new_length == 0) {
            if (buf != NULL) {
                self->text.length = 0;
                buf[0] = 0;
            }
            goto done;
        }
        if (self->text.room < new_length) {
            CALL(String_Grow, &self->text, new_length);
        }
    }

    {
        uint8_t *dest = (uint8_t *)self->text.text;
        uint32_t old_length = self->text.length;
        uint32_t index = (uint32_t)pos;
        CALL(Mem_MoveBytes, dest + index + 1, dest + index, old_length - index);
    }
    {
        uint8_t *dest = (uint8_t *)self->text.text;
        dest[(uint32_t)pos] = (uint8_t)ch;
        self->text.length = new_length;
        dest[new_length] = 0;
    }

done:
    CALL(TextInput_SetText, self, &self->text);
    self->cursor = self->cursor + 1;
}

/* Erases one character from the input text, then refreshes the box. */
static uint32_t str_len32(const uint8_t *p)
{
    uint32_t n = 0;
    while (p[n] != 0) {
        ++n;
    }
    return n;
}

GAME_FN(0x44e7d0, THISCALL, uint32_t, TextInput_EraseChar, (TextInput *self, uint32_t pos))
{
    int32_t length = (int32_t)self->text.length;
    if ((int32_t)pos >= length) {
        return (uint32_t)length;
    }

    String *text = &self->text;
    uint32_t count = 1;
    if (text->length < pos) {
        CALL(String_ThrowOutOfRange);
    }

    uint8_t *buffer = (uint8_t *)text->text;
    uint32_t zero = 0;
    if (buffer != NULL) {
        uint8_t users = buffer[-1];
        if (users != 0 && users != 0xff) {
            buffer[-1] = (uint8_t)(users - 1);
            text->text = NULL;
            text->length = 0;
            text->room = 0;
            uint32_t n = str_len32(buffer);
            CALL(String_AssignN, text, buffer, n);
            zero = 0;
        }
    }

    uint32_t old_length = text->length;
    uint32_t remaining = old_length - pos;
    if (remaining < 1) {
        count = remaining;
        if (count <= zero) {
            return CALL(TextInput_SetText, self, text);
        }
    }

    {
        uint8_t *p = (uint8_t *)text->text;
        uint32_t move_count = old_length - count - pos;
        CALL(Mem_MoveBytes, p + pos, p + count + pos, move_count);
    }

    uint32_t new_length = text->length - count;
    if (new_length > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }

    uint8_t *current = (uint8_t *)text->text;
    if (current != NULL) {
        uint8_t users = current[-1];
        if (users != 0 && users != 0xff) {
            if (new_length == 0) {
                current[-1] = (uint8_t)(users - 1);
                CALL(String_Tidy, text, 0);
                return CALL(TextInput_SetText, self, text);
            }
            CALL(String_Grow, text, new_length);
            goto set_length;
        }
    }

    if (new_length != 0) {
        if (text->room < new_length) {
            CALL(String_Grow, text, new_length);
        }
        goto set_length;
    }

    if (current == NULL) {
        return CALL(TextInput_SetText, self, text);
    }
    text->length = 0;
    current[0] = 0;
    return CALL(TextInput_SetText, self, text);

set_length:
    {
        uint8_t *p = (uint8_t *)text->text;
        text->length = new_length;
        p[new_length] = 0;
    }
    return CALL(TextInput_SetText, self, text);
}

static uint32_t text_length(const char *text) {
    uint32_t n = 0;
    while (text[n]) n++;
    return n;
}

/* the character at position i of a string, unsharing its text first; the empty text when out of range */
static char *Str_CharAt(String *s, uint32_t i) {
    if (s->length < i || s->text == NULL) return (char *)ADDR(String_Empty);
    CALL(String_Freeze, s);
    return s->text + i;
}

/* per-frame key handling of the one line input box: cursor movement, inserting typed characters that are safe in a file name, erasing */
GAME_FN(0x44e900, THISCALL, void, TextInput_HandleKeys, (TextInput *self)) {
    TextKeys *keys = (TextKeys *)self->keyboard;
    String combined, scratch;

    if (self->active == 0) return;

    if ((uint8_t)CALL(Keys_IsPressed, &keys->keys, KEY_RIGHT) ||
        (keys->idle_frames > 0x10 && (uint8_t)CALL(Keys_IsHeld, &keys->keys, KEY_RIGHT))) {
        int32_t size;
        int32_t next;
        if (self->cursor_x.first == NULL) size = 0;
        else size = (int32_t)(self->cursor_x.last - self->cursor_x.first) >> 2;
        next = self->cursor + 1;
        if (next < size - 1) {
            self->blink = 0;
            self->cursor = next;
        } else if (self->cursor_x.first == NULL) {
            self->blink = 0;
            self->cursor = -1;
        } else {
            self->blink = 0;
            self->cursor = ((int32_t)(self->cursor_x.last - self->cursor_x.first) >> 2) - 1;
        }
    }

    if ((uint8_t)CALL(Keys_IsPressed, &keys->keys, KEY_LEFT) ||
        (keys->idle_frames > 0x10 && (uint8_t)CALL(Keys_IsHeld, &keys->keys, KEY_LEFT))) {
        int32_t prev = self->cursor - 1;
        self->blink = 0;
        self->cursor = prev <= 0 ? 0 : prev;
    }

    if ((uint8_t)CALL(Keys_IsPressed, &keys->keys, 0xb)) {
        self->cursor = 0;
        self->blink = 0;
    }

    if ((uint8_t)CALL(Keys_IsPressed, &keys->keys, 0xc)) {
        int32_t size;
        if (self->cursor_x.first == NULL) size = 0;
        else size = (int32_t)(self->cursor_x.last - self->cursor_x.first) >> 2;
        self->blink = 0;
        self->cursor = size - 1;
    }

    if (FIELD(int32_t, Keyboard_Object, 0x11c) == 2 && self->text.length < 20) {
        uint32_t i;
        char c;
        CALL(String_Tidy, &combined, 0);
        if (FIELD(int32_t, Keyboard_Object, 0x11c) == 2) {
            const char *typed = (const char *)Keyboard_Object + 0x114;
            CALL(String_AssignN, &combined, typed, text_length(typed));
            CALL(String_AppendN, &combined, (uint8_t *)DeckTable_SearchText, text_length(DeckTable_SearchText));
        } else {
            uint32_t n = text_length(DeckTable_SearchText);
            if ((uint8_t)CALL(String_Reserve, &combined, n, 1)) {
                uint32_t k;
                char *d = combined.text;
                const char *s = DeckTable_SearchText;
                for (k = 0; k < n; k++) d[k] = s[k];
                CALL(String_SetLength, &combined, n);
            }
        }
        if (combined.text != NULL) CALL(String_Freeze, &combined);
        CALL(String_Tidy, &scratch, 0);
        i = 0;
        for (;;) {
            if (*Str_CharAt(&combined, i) == 0) break;
            c = *Str_CharAt(&combined, i);
            switch (c) {
            case ' ': case '"': case '*': case '/': case ':':
            case '<': case '>': case '?': case '\\': case '|':
                goto stop;
            default:
                break;
            }
            {
                uint8_t ch = (uint8_t)*Str_CharAt(&combined, i);
                CALL(TextInput_InsertChar, self, (uint32_t)ch, self->cursor);
            }
            i++;
            self->blink = 0;
        }
stop:
        CALL(String_Tidy, &scratch, 1);
        CALL(String_Tidy, &combined, 1);
    }

    if ((uint8_t)CALL(Keys_IsPressed, &keys->keys, 0xa) ||
        (keys->idle_frames > 0x10 && (uint8_t)CALL(Keys_IsHeld, &keys->keys, 0xa))) {
        CALL(TextInput_EraseChar, self, self->cursor);
        self->blink = 0;
    }

    if ((uint8_t)CALL(Keys_IsPressed, &keys->keys, 9) ||
        (keys->idle_frames > 0x10 && (uint8_t)CALL(Keys_IsHeld, &keys->keys, 9))) {
        int32_t cur = self->cursor;
        if (cur != 0) {
            int32_t prev;
            CALL(TextInput_EraseChar, self, (uint32_t)(cur - 1));
            prev = self->cursor - 1;
            self->blink = 0;
            self->cursor = prev <= 0 ? 0 : prev;
        }
    }
}

/* picks the index of the array element closest to (x - self->base) and stores it at +0x28 */
typedef struct EcdIndexObj EcdIndexObj;

struct EcdIndexObj {
    int32_t base;          /* 0x00 */
    uint8_t pad_04[0x24];  /* 0x04 */
    int32_t selected;      /* 0x28 */
    int32_t flag;          /* 0x2c */
    uint8_t pad_30[4];     /* 0x30 */
    int32_t *begin;        /* 0x34 */
    int32_t *end;          /* 0x38 */
};
_Static_assert(offsetof(EcdIndexObj, selected) == 0x28 && offsetof(EcdIndexObj, flag) == 0x2c &&
               offsetof(EcdIndexObj, begin) == 0x34 && offsetof(EcdIndexObj, end) == 0x38, "EcdIndexObj");

/* absolute value the way the original's cdq / xor / sub did it, INT_MIN stays INT_MIN */
static int32_t EcdCdaqAbs(int32_t v) {
    int32_t sign = (v < 0) ? -1 : 0;
    return (int32_t)(((uint32_t)v ^ (uint32_t)sign) - (uint32_t)sign);
}

/* Puts the cursor at the character nearest to a screen x. */
GAME_FN(0x44ecd0, THISCALL, int32_t, TextInput_SetCursorAt, (EcdIndexObj *self, int32_t x)) {
    int32_t target = (int32_t)((uint32_t)x - (uint32_t)self->base);
    int32_t best = 0;
    int32_t i = 0;

    for (;;) {
        int32_t count = 0;
        if (self->begin != NULL)
            count = (int32_t)((uint32_t)(uintptr_t)self->end - (uint32_t)(uintptr_t)self->begin) >> 2;
        if (i >= count) break;

        if (EcdCdaqAbs((int32_t)((uint32_t)self->begin[best] - (uint32_t)target)) >
            EcdCdaqAbs((int32_t)((uint32_t)self->begin[i] - (uint32_t)target)))
            best = i;
        i++;
    }

    self->selected = best;
    self->flag = 0;
    return best;
}

/* Draws the text and its cursor, the cursor only while it shows. */
GAME_FN(0x44ed60, THISCALL, void, TextInput_Draw, (TextInput *self, Surface *surface)) {
    int32_t rect[4];
    CALL(TextKeys_Update, self->keyboard);
    VCALL(surface, 0x4c, self->sprite, self->x, self->y, 0, 0, self);
    if (!self->active) return;
    int32_t *offsets = (int32_t *)self->cursor_x.first;
    int32_t x = offsets[self->cursor] + self->x;
    if (self->blink < 0x80) {
        rect[0] = x;
        rect[1] = self->y;
        rect[2] = x + 1;
        rect[3] = self->height - 1;
        uint32_t fill = CALL(Surface_GetFillColor, surface);
        CALL(Surface_SetFillColor, surface, self->color);
        VCALL(surface, SURFACE_FILL_RECT, rect);
        CALL(Surface_SetFillColor, surface, fill);
    }
    self->blink = (self->blink + 8) & 0xff;
}

GAME_EMPTY_INIT(0x44ef10, MenuSound_StaticInit)
