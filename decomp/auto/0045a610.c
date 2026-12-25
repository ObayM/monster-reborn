#include "../decomp.h"

/* HTML-ish markup tokenizer: fetches next char/token and handles <BR>, <P>, <B>, <FONT>, </FONT> */
GAME_FN(0x45a610, THISCALL, uint32_t, TextLayout_NextToken, (uint8_t *self, uint32_t *out)) {
    uint32_t local_8 = 0;
    uint32_t cur = (uint32_t)(self + 0xe4);

    if (FIELD(uint32_t, self, 0x374) != 0) {
        uint32_t v = FIELD(uint32_t, self, 0x374);
        *out = v;
        uint32_t r = FIELD(uint32_t, self, 0x378);
        FIELD(uint32_t, self, 0x374) = 0;
        return r;
    }

    if (FIELD(uint8_t *, self, 0x39c) != 0) {
        uint8_t *p = FIELD(uint8_t *, self, 0x39c);
        *out = *p;
        uint8_t *np = FIELD(uint8_t *, self, 0x39c) + 1;
        FIELD(uint8_t *, self, 0x39c) = np;
        if (*np == 0) {
            FIELD(uint8_t *, self, 0x39c) = 0;
        }
        return 0;
    }

    for (;;) {
        uint8_t c = *FIELD(uint8_t *, self, 0xe4);
        if (c == 0) return 2;

        if (c == '<') {
            if ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, cur, STR(0x5eb5d8, "<BR>"))) return 1;

            if ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, cur, STR(0x5ebe94, "</P>"))) {
                FIELD(uint32_t, self, 0xd8) = 0;
                return 1;
            }

            if ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, cur, STR(0x5ebe8c, "<HR>"))) return 2;

            if ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, cur, STR(0x5ebe88, "<B>"))) {
                FIELD(uint8_t, self, 0xd4) = 1;
                continue;
            }

            if ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, cur, STR(0x5ebe80, "</B>"))) {
                FIELD(uint8_t, self, 0xd4) = 0;
                continue;
            }

            if ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, cur, STR(0x5ebe78, "<FONT"))) {
                CALL(Vector_InsertN32, self + 0xa4, FIELD(uint32_t, self, 0xac), 1, self + 0x98);
                CALL(Vector_InsertN32, self + 0xb4, FIELD(uint32_t, self, 0xbc), 1, self + 0x9c);
                CALL(Vector_InsertN32, self + 0xc4, FIELD(uint32_t, self, 0xcc), 1, self + 0xa0);

                for (;;) {
                    if (CALL_THIS(AT_Text_AtEnd, self, cur)) return 3;

                    if ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, cur, STR(0x5ebe70, "size="))) {
                        if (CALL_THIS(AT_TextLayout_ParseQuotedInt, self, cur, (uint32_t)&local_8)) return 3;

                        uint32_t bu = FIELD(uint32_t, self, 0x94);
                        int32_t b = (int32_t)bu;
                        int32_t v = (int32_t)local_8;
                        int32_t r;

                        switch (v) {
                        case 0: r = b; break;
                        case 1: r = (int32_t)(bu * 3u) / 2; break;
                        case 2: r = (int32_t)(bu << 1); break;
                        case 3: r = (int32_t)(bu * 3u); break;
                        case 4: r = (int32_t)(bu << 2); break;
                        case -4: r = b / 4; break;
                        case -3: r = b / 3; break;
                        case -2: r = b / 2; break;
                        case -1: r = (int32_t)(bu << 1) / 3; break;
                        default: r = (int32_t)(bu * local_8); break;
                        }

                        FIELD(uint32_t, self, 0x9c) = (uint32_t)r;
                        continue;
                    }

                    if ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, cur, STR(0x5ebe68, "color="))) {
                        if (CALL_THIS(AT_TextLayout_ParseQuotedColor, self, cur, (uint32_t)(self + 0xa0))) return 3;
                        continue;
                    }

                    if ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, cur, 0x5ebe64)) break;
                }
                continue;
            }

            if ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, cur, STR(0x5ebe5c, "</FONT>"))) {
                if (FIELD(uint32_t, self, 0xa8) != 0 &&
                    ((FIELD(uint32_t, self, 0xac) - FIELD(uint32_t, self, 0xa8)) & 0xfffffffcu) != 0) {
                    FIELD(uint32_t, self, 0x98) = FIELD(uint32_t *, self, 0xac)[-1];
                    FIELD(uint32_t, self, 0xac) -= 4;
                    FIELD(uint32_t, self, 0x9c) = FIELD(uint32_t *, self, 0xbc)[-1];
                    FIELD(uint32_t, self, 0xbc) -= 4;
                    FIELD(uint32_t, self, 0xa0) = FIELD(uint32_t *, self, 0xcc)[-1];
                    FIELD(uint32_t, self, 0xcc) -= 4;
                }
                continue;
            }
        }

        *out = *FIELD(uint8_t *, self, 0xe4);
        FIELD(uint8_t *, self, 0xe4) = FIELD(uint8_t *, self, 0xe4) + 1;
        uint32_t ch = *out;
        if (ch == 10) continue;
        if (ch != 13) return 0;
        FIELD(uint32_t, self, 0xe0) += 1;
    }
}
