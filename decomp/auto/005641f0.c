#include "../decomp.h"

/* parse next token/char from the HTML-like text cursor; 0=char, 1=BR, 2=end/HR, 3=error */
GAME_FN(0x5641f0, THISCALL, uint32_t, TextParser_NextToken, (uint8_t *self, uint32_t *out))
{
    uint32_t *pcursor;
    uint32_t r;
    int32_t local;

    if (FIELD(uint32_t, self, 0x374) != 0) {
        *out = FIELD(uint32_t, self, 0x374);
        r = FIELD(uint32_t, self, 0x378);
        FIELD(uint32_t, self, 0x374) = 0;
        return r;
    }

    if (FIELD(uint32_t, self, 0x39c) != 0) {
        uint8_t *p = (uint8_t *)FIELD(uint32_t, self, 0x39c);
        uint32_t ch = (uint32_t)*p;
        *out = ch;
        p = (uint8_t *)FIELD(uint32_t, self, 0x39c) + 1;
        FIELD(uint32_t, self, 0x39c) = (uint32_t)p;
        if ((*(uint8_t *)(ADDR(Codepage_LeadByteFlags) + (ch & 0xffu)) & 4u) != 0) {
            ch = ch | ((uint32_t)*p << 8);
            *out = ch;
            p = (uint8_t *)FIELD(uint32_t, self, 0x39c) + 1;
            FIELD(uint32_t, self, 0x39c) = (uint32_t)p;
        }
        if (*p == 0)
            FIELD(uint32_t, self, 0x39c) = 0;
        return 0;
    }

    pcursor = (uint32_t *)(self + 0xe4);

main_loop:
    if (*(uint8_t *)(*pcursor) == 0)
        return 2;

    if ((CALL(TextLayout_MatchTag, pcursor, (const char *)STR(0x5eb5d8, "<BR>")) & 0xffu) != 0)
        return 1;
    if ((CALL(TextLayout_MatchTag, pcursor, (const char *)STR(0x5ebe94, "</P>")) & 0xffu) != 0) {
        FIELD(uint32_t, self, 0xd8) = 0;
        return 1;
    }
    if ((CALL(TextLayout_MatchTag, pcursor, (const char *)STR(0x5ebe8c, "<HR>")) & 0xffu) != 0)
        return 2;
    if ((CALL(TextLayout_MatchTag, pcursor, (const char *)STR(0x5ebe88, "<B>")) & 0xffu) != 0) {
        FIELD(uint8_t, self, 0xd4) = 1;
        goto main_loop;
    }
    if ((CALL(TextLayout_MatchTag, pcursor, (const char *)STR(0x5ebe80, "</B>")) & 0xffu) != 0) {
        FIELD(uint8_t, self, 0xd4) = 0;
        goto main_loop;
    }

    if ((CALL(TextLayout_MatchTag, pcursor, (const char *)STR(0x5ebe78, "<FONT")) & 0xffu) != 0) {
        CALL(Vector_InsertN32, (uint32_t *)(self + 0xa4), (uint32_t *)FIELD(uint32_t, self, 0xac), 1u, (uint32_t *)(self + 0x98));
        CALL(Vector_InsertN32, (uint32_t *)(self + 0xb4), (uint32_t *)FIELD(uint32_t, self, 0xbc), 1u, (uint32_t *)(self + 0x9c));
        CALL(Vector_InsertN32, (uint32_t *)(self + 0xc4), (uint32_t *)FIELD(uint32_t, self, 0xcc), 1u, (uint32_t *)(self + 0xa0));

        for (;;) {
            if (CALL(Text_AtEnd, pcursor) != 0)
                return 3;
            if ((CALL(TextLayout_MatchTag, pcursor, (const char *)STR(0x5ebe70, "size=")) & 0xffu) != 0) {
                uint32_t sz, u;
                int32_t v;
                if (CALL(TextLayout_ParseQuotedInt, pcursor, &local) != 0)
                    return 3;
                sz = FIELD(uint32_t, self, 0x94);
                if ((uint32_t)local + 4u > 8u) {
                    v = (int32_t)(sz * (uint32_t)local);
                } else {
                    switch (local) {
                    case -4: v = (int32_t)sz / 4; break;
                    case -3: v = (int32_t)sz / 3; break;
                    case -2: v = (int32_t)sz / 2; break;
                    case -1: v = (int32_t)(sz << 1) / 3; break;
                    case 0:  v = (int32_t)sz; break;
                    case 1:  v = (int32_t)(sz * 3u) / 2; break;
                    case 2:  v = (int32_t)(sz << 1); break;
                    case 3:  v = (int32_t)(sz * 3u); break;
                    case 4:  v = (int32_t)(sz << 2); break;
                    default: v = (int32_t)(sz * (uint32_t)local); break;
                    }
                }
                u = (uint32_t)v;
                FIELD(uint32_t, self, 0x9c) = u;
                continue;
            }
            if ((CALL(TextLayout_MatchTag, pcursor, (const char *)STR(0x5ebe68, "color=")) & 0xffu) != 0) {
                if (CALL(TextLayout_ParseQuotedColor, pcursor, (uint32_t *)(self + 0xa0)) != 0)
                    return 3;
                continue;
            }
            if ((CALL(TextLayout_MatchTag, pcursor, (const char *)0x5ebe64) & 0xffu) != 0)
                break;
        }
        goto main_loop;
    }

    if ((CALL(TextLayout_MatchTag, pcursor, (const char *)STR(0x5ebe5c, "</FONT>")) & 0xffu) != 0) {
        uint32_t first = FIELD(uint32_t, self, 0xa8);
        if (first != 0) {
            uint32_t last = FIELD(uint32_t, self, 0xac);
            if (((last - first) & 0xfffffffcU) != 0) {
                uint32_t p1 = FIELD(uint32_t, self, 0xac);
                FIELD(uint32_t, self, 0x98) = *(uint32_t *)(p1 - 4);
                FIELD(uint32_t, self, 0xac) = FIELD(uint32_t, self, 0xac) - 4;
                uint32_t p2 = FIELD(uint32_t, self, 0xbc);
                FIELD(uint32_t, self, 0x9c) = *(uint32_t *)(p2 - 4);
                FIELD(uint32_t, self, 0xbc) = FIELD(uint32_t, self, 0xbc) - 4;
                uint32_t p3 = FIELD(uint32_t, self, 0xcc);
                FIELD(uint32_t, self, 0xa0) = *(uint32_t *)(p3 - 4);
                FIELD(uint32_t, self, 0xcc) = FIELD(uint32_t, self, 0xcc) - 4;
            }
        }
        goto main_loop;
    }

    {
        uint32_t ch = (uint32_t)*(uint8_t *)(FIELD(uint32_t, self, 0xe4));
        *out = ch;
        uint32_t c2 = FIELD(uint32_t, self, 0xe4) + 1;
        FIELD(uint32_t, self, 0xe4) = c2;
        if (*out == 10)
            goto main_loop;
        if (*out == 13) {
            FIELD(uint32_t, self, 0xe0) = FIELD(uint32_t, self, 0xe0) + 1;
            goto main_loop;
        }
        if ((*(uint8_t *)(ADDR(Codepage_LeadByteFlags) + (*out & 0xffu)) & 4u) == 0)
            return 0;
        *out = *out | ((uint32_t)*(uint8_t *)c2 << 8);
        FIELD(uint32_t, self, 0xe4) = FIELD(uint32_t, self, 0xe4) + 1;
        return 0;
    }
}
