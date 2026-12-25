#include "../types/text_layout.h"

enum { TEXTLAYOUT_ADD_WORD = 0x2c };

/* laid out like the original's frame: a string length that runs past ch reads on into word */
typedef struct WordFrame {
    uint8_t pad[3];
    uint8_t in_word;
    uint32_t ch;                /* one character, as NextToken hands it over */
    String word;
} WordFrame;

static uint32_t StrLen_45a0b0(const uint8_t *s) {
    const uint8_t *p = s;
    while (*p != 0) {
        p++;
    }
    return (uint32_t)(p - s);
}

static void CopyBytes_45a0b0(uint8_t *dst, const uint8_t *src, uint32_t n) {
    while (n != 0) {
        *dst++ = *src++;
        n--;
    }
}

/* lets go of a string's buffer: the byte in front of the text counts the other users */
static void Buffer_Release(uint8_t *text) {
    if (text != 0) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }
}

/* Splits text into words and queues each one. */
GAME_FN(0x45a0b0, THISCALL, void, TextLayout_AddText, (TextLayout *self, uint32_t count))
{
    WordFrame f;

    if (self->parsing == 0)
        return;
    if (count == 0)
        return;

    for (;;) {
        f.word.alloc = (uint8_t)count;
        f.word.text = NULL;
        uint32_t blank_length = StrLen_45a0b0((const uint8_t *)ADDR(String_Blank));
        f.word.length = 0;
        f.word.room = 0;
        CALL(String_AssignN, &f.word, ADDR(String_Blank), blank_length);

        f.ch = 0;
        f.in_word = 0;
        uint32_t token = CALL(TextLayout_NextToken, self, &f.ch);

        if (token == 2) {
            self->parsing = 0;
            Buffer_Release((uint8_t *)f.word.text);
            return;
        }
        if (token != 1) {
            /* gathers characters up to the end of the word or the next tag */
            do {
                uint32_t added = StrLen_45a0b0((const uint8_t *)&f.ch);
                uint32_t npos = String_NoPosition;

                if (npos - f.word.length <= added)
                    CALL(String_ThrowLengthError);

                if (added != 0) {
                    uint32_t new_length = f.word.length + added;
                    if ((uint8_t)CALL(String_Reserve, &f.word, new_length, 0) != 0) {
                        CopyBytes_45a0b0((uint8_t *)f.word.text + f.word.length, (const uint8_t *)&f.ch, added);
                        f.word.length = new_length;
                        f.word.text[new_length] = 0;
                    }
                }

                if (f.ch == ' ' || f.ch == '-') {
                    if (f.in_word != 0)
                        break;
                } else {
                    f.in_word = 1;
                    if (*self->current.text == '<')
                        break;
                }
            } while (CALL(TextLayout_NextToken, self, &f.ch) == 0);

            VCALL(self, TEXTLAYOUT_ADD_WORD, &self->current, &f.word, FIELD(uint32_t, self->current_slot, 4));

            count--;
            uint8_t *text = (uint8_t *)f.word.text;
            self->current_slot += 8;
            Buffer_Release(text);
        } else {
            Buffer_Release((uint8_t *)f.word.text);
        }

        String_Reset(&f.word);
        if (count == 0)
            return;
    }
}
