#include "../decomp.h"

/* the keyboard of the text fields */
typedef struct {
    uint8_t unknown_00[0x0c];
    uint32_t message;       /* 0x0c  the window message, 0 once handled */
    uint32_t key;           /* 0x10  the key in the low byte, its scan code in the high word */
    uint8_t state[0x100];   /* 0x14  of all keys */
    char typed[4];          /* 0x114 the text to insert */
    uint32_t accent;        /* 0x118 waiting for its letter */
    uint32_t result;        /* 0x11c 0 nothing, 1 a key, 2 text */
    uint8_t alt, ctrl, shift;
    uint32_t pressed;       /* 0x124 */
} Typing;

/* turns a key that went down into a letter for text fields, with accents typed before their letter (^ ` ' " ~) */
GAME_FN(0x47a790, THISCALL, void, Keyboard_TypeKey, (Typing *self)) {
    static const uint8_t accented[5][52] = {
        "\302BCD\312FGH\316JKLMN\324PQRST\333VWXYZ" "\342bcd\352fgh\356jklmn\364pqrst\373vwxyz",
        "\300BCD\310FGH\314JKLMN\322PQRST\331VWXYZ" "\340bcd\350fgh\354jklmn\362pqrst\371vwxyz",
        "\301BCD\311FGH\315JKLMN\323PQRST\332VWX\335Z" "\341bcd\351fgh\355jklmn\363pqrst\372vwx\375z",
        "\304BCD\313FGH\317JKLMN\326PQRST\334VWXYZ" "\344bcd\353fgh\357jklmn\366pqrst\374vwx\377z",
        "\303BCDEFGHIJKLM\321\325PQRSTUVWXYZ" "\343bcdefghijklm\361\365pqrstuvwxyz",
    };
    uint8_t key = self->key;
    uint32_t message = self->message;
    uint32_t down = message == 0x100 || message == 0x104;
    uint16_t out[3] = { 0 };

    switch (key) {
    case 0x10: self->shift = down; goto done;
    case 0x11: self->ctrl = down; goto done;
    case 0x12: self->alt = down; goto done;
    }
    if (message != 0x100) {
        self->result = 0;
        goto done;
    }
    self->result = 1;
    self->pressed = key;
    WIN32(ToAscii, key, self->key >> 16, self->state, out, 0);
    out[0] &= 0xff;
    uint16_t special = CALL(Keyboard_GetAccentedChar, self, out, (uint8_t)self->key, 0);
    if (special) out[0] = special;
    if (out[0] < 0x20) goto done;

    uint32_t accents = 0;
    switch (WIN32(GetKeyboardLayout, 0) & 0xff) {
    case 7: accents = 7; break;
    case 10: accents = 0x1f; break;
    case 12: accents = 0x1b; break;
    }
    uint32_t c = out[0];
    uint32_t accent = 0;
    switch (c) {
    case '^': accent = 1; break;
    case '`': accent = 2; break;
    case '~': accent = 16; break;
    case 0x81: accent = self->shift ? 8 : 4; break;
    case 0xa8: accent = 8; break;
    case 0xb4: accent = 4; break;
    }
    accent &= accents;
    int alone = 0;   /* alone: the accent doesn't go with this letter, so both are typed */
    if (self->accent && !accent) {
        alone = 1;
        if (c >= 'A' && c <= 'Z' || c >= 'a' && c <= 'z') {
            int lowercase = CALL(Ctype_IsLower, c) != 0;
            /* flat: a row past its end runs into the next one */
            int row = CALL_THIS(AT_Bit_CountTrailingZeros, self, self->accent);
            uint16_t combined = (&accented[0][0])[52 * row + (int)out[0] - 'A' - 6 * lowercase];
            if (combined != out[0]) {
                out[0] = combined;
                alone = 0;
            }
        }
    }
    if (accent && accent != self->accent) {
        self->accent = accent;
        goto done;
    }
    if (accent) {
        out[1] = out[0];
    } else if (self->accent && alone) {
        out[1] = out[0];
        /* the accent on its own, 4 bytes apart in the table */
        out[0] = Keyboard_WaitKeyCodes[CALL_THIS(AT_Bit_CountTrailingZeros, self, self->accent) * 2];
    } else {
        out[1] = 0;
    }
    CALL(String_WcstombsThreadSafe, self->typed, out, 3);
    self->result = 2;
    self->accent = 0;
done:
    self->message = 0;
}
