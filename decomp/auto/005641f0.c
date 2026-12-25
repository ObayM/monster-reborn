#include "../decomp.h"

/* parse next token/char from the HTML-like text cursor; 0=char, 1=BR, 2=end/HR, 3=error */
GAME_FN(0x5641f0, THISCALL, uint32_t, TextParser_NextToken, (uint8_t *self, uint32_t *out))
{
    uint32_t *cursor;
    uint32_t result;
    int32_t size_arg;

    if (FIELD(uint32_t, self, 0x374) != 0) {
        *out = FIELD(uint32_t, self, 0x374);
        result = FIELD(uint32_t, self, 0x378);
        FIELD(uint32_t, self, 0x374) = 0;
        return result;
    }

    if (FIELD(uint32_t, self, 0x39c) != 0) {
        uint8_t *pushed = (uint8_t *)FIELD(uint32_t, self, 0x39c);
        uint32_t ch = (uint32_t)*pushed;
        *out = ch;
        pushed = (uint8_t *)FIELD(uint32_t, self, 0x39c) + 1;
        FIELD(uint32_t, self, 0x39c) = (uint32_t)pushed;
        if ((Codepage_LeadByteFlags[ch & 0xff] & 4) != 0) {
            ch = ch | ((uint32_t)*pushed << 8);
            *out = ch;
            pushed = (uint8_t *)FIELD(uint32_t, self, 0x39c) + 1;
            FIELD(uint32_t, self, 0x39c) = (uint32_t)pushed;
        }
        if (*pushed == 0)
            FIELD(uint32_t, self, 0x39c) = 0;
        return 0;
    }

    cursor = (uint32_t *)(self + 0xe4);

main_loop:
    if (*(uint8_t *)*cursor == 0)
        return 2;

    if ((CALL(TextLayout_MatchTag, cursor, (const char *)STR(0x5eb5d8, "<BR>")) & 0xff) != 0)
        return 1;
    if ((CALL(TextLayout_MatchTag, cursor, (const char *)STR(0x5ebe94, "</P>")) & 0xff) != 0) {
        FIELD(uint32_t, self, 0xd8) = 0;
        return 1;
    }
    if ((CALL(TextLayout_MatchTag, cursor, (const char *)STR(0x5ebe8c, "<HR>")) & 0xff) != 0)
        return 2;
    if ((CALL(TextLayout_MatchTag, cursor, (const char *)STR(0x5ebe88, "<B>")) & 0xff) != 0) {
        FIELD(uint8_t, self, 0xd4) = 1;
        goto main_loop;
    }
    if ((CALL(TextLayout_MatchTag, cursor, (const char *)STR(0x5ebe80, "</B>")) & 0xff) != 0) {
        FIELD(uint8_t, self, 0xd4) = 0;
        goto main_loop;
    }

    if ((CALL(TextLayout_MatchTag, cursor, (const char *)STR(0x5ebe78, "<FONT")) & 0xff) != 0) {
        CALL(Vector_InsertN32, (uint32_t *)(self + 0xa4), (uint32_t *)FIELD(uint32_t, self, 0xac), 1u, (uint32_t *)(self + 0x98));
        CALL(Vector_InsertN32, (uint32_t *)(self + 0xb4), (uint32_t *)FIELD(uint32_t, self, 0xbc), 1u, (uint32_t *)(self + 0x9c));
        CALL(Vector_InsertN32, (uint32_t *)(self + 0xc4), (uint32_t *)FIELD(uint32_t, self, 0xcc), 1u, (uint32_t *)(self + 0xa0));

        for (;;) {
            uint32_t base_size;
            int32_t scaled_size;

            if (CALL(Text_AtEnd, cursor) != 0)
                return 3;
            if ((CALL(TextLayout_MatchTag, cursor, (const char *)STR(0x5ebe70, "size=")) & 0xff) != 0) {
                if (CALL(TextLayout_ParseQuotedInt, cursor, &size_arg) != 0)
                    return 3;
                base_size = FIELD(uint32_t, self, 0x94);
                if ((uint32_t)size_arg + 4 > 8) {
                    scaled_size = (int32_t)(base_size * (uint32_t)size_arg);
                } else {
                    switch (size_arg) {
                    case -4: scaled_size = (int32_t)base_size / 4; break;
                    case -3: scaled_size = (int32_t)base_size / 3; break;
                    case -2: scaled_size = (int32_t)base_size / 2; break;
                    case -1: scaled_size = (int32_t)(base_size << 1) / 3; break;
                    case 0:  scaled_size = (int32_t)base_size; break;
                    case 1:  scaled_size = (int32_t)(base_size * 3u) / 2; break;
                    case 2:  scaled_size = (int32_t)(base_size << 1); break;
                    case 3:  scaled_size = (int32_t)(base_size * 3u); break;
                    case 4:  scaled_size = (int32_t)(base_size << 2); break;
                    default: scaled_size = (int32_t)(base_size * (uint32_t)size_arg); break;
                    }
                }
                FIELD(uint32_t, self, 0x9c) = (uint32_t)scaled_size;
                continue;
            }
            if ((CALL(TextLayout_MatchTag, cursor, (const char *)STR(0x5ebe68, "color=")) & 0xff) != 0) {
                if (CALL(TextLayout_ParseQuotedColor, cursor, (uint32_t *)(self + 0xa0)) != 0)
                    return 3;
                continue;
            }
            if ((CALL(TextLayout_MatchTag, cursor, (const char *)ADDR(TextLayout_TagEndChar)) & 0xff) != 0)
                break;
        }
        goto main_loop;
    }

    if ((CALL(TextLayout_MatchTag, cursor, (const char *)STR(0x5ebe5c, "</FONT>")) & 0xff) != 0) {
        uint32_t first = FIELD(uint32_t, self, 0xa8);
        if (first != 0) {
            uint32_t last = FIELD(uint32_t, self, 0xac);
            if (((last - first) & 0xfffffffcU) != 0) {
                uint32_t font_pos = FIELD(uint32_t, self, 0xac);
                FIELD(uint32_t, self, 0x98) = *(uint32_t *)(font_pos - 4);
                FIELD(uint32_t, self, 0xac) = FIELD(uint32_t, self, 0xac) - 4;
                uint32_t size_pos = FIELD(uint32_t, self, 0xbc);
                FIELD(uint32_t, self, 0x9c) = *(uint32_t *)(size_pos - 4);
                FIELD(uint32_t, self, 0xbc) = FIELD(uint32_t, self, 0xbc) - 4;
                uint32_t color_pos = FIELD(uint32_t, self, 0xcc);
                FIELD(uint32_t, self, 0xa0) = *(uint32_t *)(color_pos - 4);
                FIELD(uint32_t, self, 0xcc) = FIELD(uint32_t, self, 0xcc) - 4;
            }
        }
        goto main_loop;
    }

    {
        uint32_t ch = (uint32_t)*(uint8_t *)FIELD(uint32_t, self, 0xe4);
        *out = ch;
        uint32_t next = FIELD(uint32_t, self, 0xe4) + 1;
        FIELD(uint32_t, self, 0xe4) = next;
        if (*out == '\n')
            goto main_loop;
        if (*out == '\r') {
            FIELD(uint32_t, self, 0xe0) = FIELD(uint32_t, self, 0xe0) + 1;
            goto main_loop;
        }
        if ((Codepage_LeadByteFlags[*out & 0xff] & 4) == 0)
            return 0;
        *out = *out | ((uint32_t)*(uint8_t *)next << 8);
        FIELD(uint32_t, self, 0xe4) = FIELD(uint32_t, self, 0xe4) + 1;
        return 0;
    }
}
