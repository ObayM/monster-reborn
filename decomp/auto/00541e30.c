#include "../decomp.h"

/* In-place MBCS-aware lowercase of a ref-counted string object (copy-on-write first) */
GAME_FN(0x541e30, CDECLCALL, void, String_MakeLower, (uint8_t *self)) {
    uint8_t *text = FIELD(uint8_t *, self, 4);
    if (text != NULL && text[-1] != 0 && text[-1] != 0xff) {
        uint32_t length = FIELD(uint32_t, self, 8);
        if (length > 0xfffffffd) {
            CALL(String_ThrowLengthError);
        }
        uint8_t *reloaded = FIELD(uint8_t *, self, 4);
        if (reloaded != NULL && reloaded[-1] != 0 && reloaded[-1] != 0xff) {
            if (length == 0) {
                reloaded[-1]--;
                CALL(String_Tidy, self, length);
                goto frozen;
            }
            CALL(String_Grow, self, length);
        } else {
            if (length == 0) {
                if (reloaded != NULL) {
                    CALL(String_SetLength, self, length);
                }
            } else if (FIELD(uint32_t, self, 0xc) < length) {
                CALL(String_Grow, self, length);
            }
        }
    }
frozen:
    if (FIELD(uint8_t *, self, 4) != NULL) {
        FIELD(uint8_t *, self, 4)[-1] = 0xff;
    }
    uint8_t *pos = FIELD(uint8_t *, self, 4);
    uint8_t lead = 0;   /* set after a lead byte, so its trail byte is left alone */
    for (;;) {
        uint8_t *text = FIELD(uint8_t *, self, 4);
        if (text != NULL && text[-1] != 0 && text[-1] != 0xff) {
            CALL(String_Reserve, self, FIELD(uint32_t, self, 8), 0);
        }
        text = FIELD(uint8_t *, self, 4);
        if (text != NULL) {
            text[-1] = 0xff;
        }
        text = FIELD(uint8_t *, self, 4);
        uint8_t *end;
        if (text == NULL) {
            end = NULL;
        } else {
            end = text + FIELD(uint32_t, self, 8);
        }
        if (pos == end) break;
        if (lead) {
            lead = 0;
            pos++;
        } else {
            uint8_t c = *pos;
            if (Codepage_LeadByteFlags[c] & 4) {
                lead = 1;
                pos++;
            } else {
                lead = 0;
                *pos = (uint8_t)CALL(Crt_ToLower, (uint32_t)(int32_t)(int8_t)c);
                pos++;
            }
        }
    }
}
