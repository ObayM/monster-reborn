#include "../types/keys.h"
#include "../types/text_input.h"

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
