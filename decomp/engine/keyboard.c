/* Typed text and accents */
#include "../decomp.h"

/* remembers the key that went down and captures the full keyboard state for later */
GAME_FN(0x47a010, THISCALL, uint32_t, Keyboard_OnMessage,
        (uint8_t *self, uint32_t arg1, uint32_t msg, uint32_t key, uint32_t arg4))
{
    if (msg == 0x100) {
        FIELD(uint32_t, self, 0x0c) = 0x100;
        FIELD(uint32_t, self, 0x10) = key;
        WIN32(GetKeyboardState, self + 0x14);
    }
    return 0;
}

/* the accented letter (Latin-1) a key gives on a German, Spanish, French or Italian keyboard,
 * from the plain letter and the key's position; 0 if none */
GAME_FN(0x47a370, THISCALL, uint32_t, Keyboard_GetAccentedChar, (uint8_t *self, const uint16_t *letter, uint32_t key, uint32_t language))
{
    static const struct { uint8_t language, letter, scan, code; } keys[] = {
        { 7, 'A', 0x28, 0xc4 }, { 7, 'O', 0x27, 0xd6 }, { 7, 'U', 0x1a, 0xdc },
        { 7, 'a', 0x28, 0xe4 }, { 7, 'o', 0x27, 0xf6 }, { 7, 's', 0x0c, 0xdf },
        { 7, 'u', 0x1a, 0xfc }, { 7, 0x81, 0x29, 0xb0 },
        { 10, '!', 0x0d, 0xa1 }, { 10, '?', 0x0d, 0xbf }, { 10, 'C', 0x2b, 0xc7 },
        { 10, 'N', 0x27, 0xd1 }, { 10, 'a', 0x29, 0xaa }, { 10, 'c', 0x2b, 0xe7 },
        { 10, 'n', 0x27, 0xf1 }, { 10, 'o', 0x29, 0xba },
        { 12, 'a', 0x0b, 0xe0 }, { 12, 'c', 0x0a, 0xe7 }, { 12, 'e', 0x03, 0xe9 },
        { 12, 'e', 0x08, 0xe8 }, { 12, 'u', 0x27, 0xf9 },
        { 16, 'a', 0x28, 0xe0 }, { 16, 'c', 0x27, 0xe7 }, { 16, 'e', 0x1a, 0xe8 },
        { 16, 'i', 0x0d, 0xec }, { 16, 'o', 0x27, 0xf2 }, { 16, 'u', 0x2b, 0xf9 },
    };
    uint32_t scan = WIN32(MapVirtualKeyA, key, 0);
    if (!language) language = WIN32(GetKeyboardLayout, 0) & 0xff;
    for (uint32_t i = 0; i < sizeof keys / sizeof *keys; i++) {
        if (keys[i].language != language || keys[i].letter != *letter || keys[i].scan != scan) continue;
        /* on Italian keyboards, the accented e' keeps its grave when shift is down */
        return language == 16 && *letter == 'e' && self[0x122] ? 0xe9 : keys[i].code;
    }
    return 0;
}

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
