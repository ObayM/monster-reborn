#include "../decomp.h"

/* HTML-ish markup tokenizer: fetches next char/token and handles <BR>, <P>, <B>, <FONT>, </FONT> */
GAME_FN(0x45a610, THISCALL, uint32_t, TextLayout_NextToken, (uint8_t *self, uint32_t *out)) {
    uint32_t size_change = 0;
    uint32_t cursor = (uint32_t)(self + 0xe4);

    if (FIELD(uint32_t, self, 0x374) != 0) {
        *out = FIELD(uint32_t, self, 0x374);
        uint32_t result = FIELD(uint32_t, self, 0x378);
        FIELD(uint32_t, self, 0x374) = 0;
        return result;
    }

    if (FIELD(uint8_t *, self, 0x39c) != 0) {
        uint8_t *pushed = FIELD(uint8_t *, self, 0x39c);
        *out = *pushed;
        uint8_t *next = FIELD(uint8_t *, self, 0x39c) + 1;
        FIELD(uint8_t *, self, 0x39c) = next;
        if (*next == 0) {
            FIELD(uint8_t *, self, 0x39c) = 0;
        }
        return 0;
    }

    for (;;) {
        uint8_t c = *FIELD(uint8_t *, self, 0xe4);
        if (c == 0) return 2;

        if (c == '<') {
            if ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, cursor, STR(0x5eb5d8, "<BR>"))) return 1;

            if ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, cursor, STR(0x5ebe94, "</P>"))) {
                FIELD(uint32_t, self, 0xd8) = 0;
                return 1;
            }

            if ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, cursor, STR(0x5ebe8c, "<HR>"))) return 2;

            if ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, cursor, STR(0x5ebe88, "<B>"))) {
                FIELD(uint8_t, self, 0xd4) = 1;
                continue;
            }

            if ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, cursor, STR(0x5ebe80, "</B>"))) {
                FIELD(uint8_t, self, 0xd4) = 0;
                continue;
            }

            if ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, cursor, STR(0x5ebe78, "<FONT"))) {
                CALL(Vector_InsertN32, self + 0xa4, FIELD(uint32_t, self, 0xac), 1, self + 0x98);
                CALL(Vector_InsertN32, self + 0xb4, FIELD(uint32_t, self, 0xbc), 1, self + 0x9c);
                CALL(Vector_InsertN32, self + 0xc4, FIELD(uint32_t, self, 0xcc), 1, self + 0xa0);

                for (;;) {
                    if (CALL_THIS(AT_Text_AtEnd, self, cursor)) return 3;

                    if ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, cursor, STR(0x5ebe70, "size="))) {
                        if (CALL_THIS(AT_TextLayout_ParseQuotedInt, self, cursor, &size_change)) return 3;

                        uint32_t base_size = FIELD(uint32_t, self, 0x94);
                        int32_t base = (int32_t)base_size;
                        int32_t amount = (int32_t)size_change;
                        int32_t size;

                        switch (amount) {
                        case 0:  size = base; break;
                        case 1:  size = (int32_t)(base_size * 3u) / 2; break;
                        case 2:  size = (int32_t)(base_size << 1); break;
                        case 3:  size = (int32_t)(base_size * 3u); break;
                        case 4:  size = (int32_t)(base_size << 2); break;
                        case -4: size = base / 4; break;
                        case -3: size = base / 3; break;
                        case -2: size = base / 2; break;
                        case -1: size = (int32_t)(base_size << 1) / 3; break;
                        default: size = (int32_t)(base_size * size_change); break;
                        }

                        FIELD(uint32_t, self, 0x9c) = (uint32_t)size;
                        continue;
                    }

                    if ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, cursor, STR(0x5ebe68, "color="))) {
                        if (CALL_THIS(AT_TextLayout_ParseQuotedColor, self, cursor, self + 0xa0)) return 3;
                        continue;
                    }

                    if ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, cursor, ADDR(TextLayout_TagEndChar))) break;
                }
                continue;
            }

            if ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, cursor, STR(0x5ebe5c, "</FONT>"))) {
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
        uint32_t character = *out;
        if (character == 10) continue;
        if (character != 13) return 0;
        FIELD(uint32_t, self, 0xe0) += 1;
    }
}
