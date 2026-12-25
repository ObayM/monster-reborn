#include "../decomp.h"

/* turns a key that went down into a letter for text fields, with accents typed before their letter (^ ` ' " ~) */
GAME_FN(0x47a790, THISCALL, void, Keyboard_TypeKey, (uint8_t *self))
{
    static const uint8_t accented[5][52] = {
        "\302BCD\312FGH\316JKLMN\324PQRST\333VWXYZ" "\342bcd\352fgh\356jklmn\364pqrst\373vwxyz",
        "\300BCD\310FGH\314JKLMN\322PQRST\331VWXYZ" "\340bcd\350fgh\354jklmn\362pqrst\371vwxyz",
        "\301BCD\311FGH\315JKLMN\323PQRST\332VWX\335Z" "\341bcd\351fgh\355jklmn\363pqrst\372vwx\375z",
        "\304BCD\313FGH\317JKLMN\326PQRST\334VWXYZ" "\344bcd\353fgh\357jklmn\366pqrst\374vwx\377z",
        "\303BCDEFGHIJKLM\321\325PQRSTUVWXYZ" "\343bcdefghijklm\361\365pqrstuvwxyz",
    };
    uint32_t key = self[0x10];
    uint32_t message = FIELD(uint32_t, self, 0xc);
    uint32_t down = message == 0x100 || message == 0x104;
    uint16_t out[3] = { 0 };

    switch (key) {
    case 0x10: self[0x122] = down; goto done;   /* shift, ctrl, alt */
    case 0x11: self[0x121] = down; goto done;
    case 0x12: self[0x120] = down; goto done;
    }
    if (message != 0x100) {
        FIELD(uint32_t, self, 0x11c) = 0;
        goto done;
    }
    FIELD(uint32_t, self, 0x11c) = 1;
    FIELD(uint32_t, self, 0x124) = key;
    WIN32(ToAscii, key, FIELD(uint32_t, self, 0x10) >> 16, self + 0x14, out, 0);
    out[0] &= 0xff;
    uint16_t special = CALL(Keyboard_GetAccentedChar, self, out, self[0x10], 0);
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
    case 0x81: accent = self[0x122] ? 8 : 4; break;
    case 0xa8: accent = 8; break;
    case 0xb4: accent = 4; break;
    }
    accent &= accents;
    int alone = 0;   /* alone: the accent doesn't go with this letter, so both are typed */
    if (FIELD(uint32_t, self, 0x118) && !accent) {
        alone = 1;
        if (c >= 'A' && c <= 'Z' || c >= 'a' && c <= 'z') {
            int lowercase = CALL(Ctype_IsLower, c) != 0;
            /* flat: a row past its end runs into the next one */
            int row = CALL_THIS(AT_Bit_CountTrailingZeros, self, FIELD(uint32_t, self, 0x118));
            uint16_t combined = (&accented[0][0])[52 * row + (int)out[0] - 'A' - 6 * lowercase];
            if (combined != out[0]) {
                out[0] = combined;
                alone = 0;
            }
        }
    }
    if (accent && accent != FIELD(uint32_t, self, 0x118)) {
        FIELD(uint32_t, self, 0x118) = accent;
        goto done;
    }
    if (accent) {
        out[1] = out[0];
    } else if (FIELD(uint32_t, self, 0x118) && alone) {
        out[1] = out[0];
        out[0] = GAME_VAR(uint16_t, ADDR(Keyboard_WaitKeyCodes) + CALL_THIS(AT_Bit_CountTrailingZeros, self, FIELD(uint32_t, self, 0x118)) * 4);
    } else {
        out[1] = 0;
    }
    CALL(String_WcstombsThreadSafe, self + 0x114, out, 3);
    FIELD(uint32_t, self, 0x11c) = 2;
    FIELD(uint32_t, self, 0x118) = 0;
done:
    FIELD(uint32_t, self, 0xc) = 0;
}
