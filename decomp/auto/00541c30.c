#include "../types/std.h"

/* takes a string's text for ourselves: breaks a shared copy apart and marks it not to be shared */
static uint8_t *Unshare(String *s, uint8_t *text) {
    if (text) {
        uint8_t users = text[-1];
        if (users != 0 && users != 0xff) {
            CALL(String_Reserve, s, s->length, 0);
            text = (uint8_t *)s->text;
        }
        if (text) {
            text[-1] = 0xff;
            text = (uint8_t *)s->text;
        }
    }
    return text;
}

/* copies a path string, stripping everything up to and including the last '\\' or '/'; empty source yields a default constant string */
GAME_FN(0x541c30, CDECLCALL, String *, Path_StripDir, (String *ret, String *src)) {
    if (src->length == 0) {
        const char *blank = (const char *)ADDR(String_Blank);
        uint32_t count = 0;
        ret->alloc = (uint8_t)(uint32_t)ret;
        CALL(String_Tidy, ret, 0);
        while (blank[count]) count++;
        if ((uint8_t)CALL(String_Reserve, ret, count, 1)) {
            uint8_t *out = (uint8_t *)ret->text;
            uint32_t i;
            for (i = 0; i < count; i++) out[i] = (uint8_t)blank[i];
            ret->length = count;
            ret->text[count] = 0;
        }
        return ret;
    } else {
        String tmp;
        uint8_t *text, *scan, *lastSeparator;
        uint32_t leadByte;
        tmp.alloc = (uint8_t)(uint32_t)ret;
        CALL(String_Tidy, &tmp, 0);
        CALL(String_AssignSub, &tmp, src, 0, String_NoPosition);
        text = Unshare(&tmp, (uint8_t *)tmp.text);

        lastSeparator = NULL;
        scan = text;
        leadByte = 0;
        while (*scan != 0) {
            uint8_t ch = *scan;
            if (leadByte) {
                leadByte = 0;
                scan++;
            } else if (Codepage_LeadByteFlags[ch] & 4) {
                leadByte = 1;
                scan++;
            } else {
                leadByte = 0;
                if (ch == 0x5c || ch == 0x2f) lastSeparator = scan;
                scan++;
            }
        }

        if (lastSeparator != NULL) {
            uint32_t pos, count;
            text = Unshare(&tmp, text);
            lastSeparator++;
            CALL(String_Freeze, &tmp);
            if (text == NULL) pos = 0;
            else pos = (uint32_t)(text - (uint8_t *)tmp.text);
            if (lastSeparator == NULL) count = 0;
            else count = (uint32_t)(lastSeparator - text);
            CALL(String_Erase, &tmp, pos, count);
        }

        ret->alloc = tmp.alloc;
        ret->text = NULL;
        ret->length = 0;
        ret->room = 0;
        CALL(String_AssignSub, ret, &tmp, 0, String_NoPosition);
        {
            uint8_t *leftover = (uint8_t *)tmp.text;
            if (leftover != NULL) {
                uint8_t users = leftover[-1];
                if (users != 0 && users != 0xff) {
                    leftover[-1] = users - 1;
                    return ret;
                }
                CALL(Mem_Free, leftover - 1);
            }
        }
        return ret;
    }
}
