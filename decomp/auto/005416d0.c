#include "../types/std.h"

/* Strips the filename from a path string, leaving the directory part, or appends a backslash if there is none. */
GAME_FN(0x5416d0, CDECLCALL, uint32_t, Path_StripFileName, (String *self)) {
    uint8_t *buf = (uint8_t *)guest_frame() + 0x10;
    /* a spare slot on the original's stack, holding the separator before the last one */
    volatile uint32_t *prev_sep = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x30);
    uint8_t c;

    if (self->length == 0)
        return 1;
    CALL(String_Freeze, self);
    uint8_t *p = (uint8_t *)self->text;
    uint32_t head = CALL(String_Substr, self, buf, 0, 2);
    const uint8_t *seps = (const uint8_t *)STR(0x5eca48, "\\\\");
    uint32_t sep_count = 0;
    while (seps[sep_count] != 0)
        sep_count++;
    uint32_t unc = CALL(String_CompareSub, head, 0, ((String *)head)->length, seps, sep_count);
    CALL(String_Tidy, buf, 1);
    if (unc == 0) {
        /* a UNC path: the computer name is not a directory, so start after the two backslashes */
        p += 2;
        if (*p == 0)
            return 1;
        uint32_t lead = 0;
        while ((c = *p) != 0) {
            if (lead) {
                lead = 0;
                p++;
                continue;
            }
            if (GAME_VAR(uint8_t, ADDR(Codepage_LeadByteFlags) + c) & 4) {
                lead = 1;
                p++;
                continue;
            }
            lead = 0;
            if (c == '\\' || c == '/') {
                p++;
                break;
            }
            p++;
        }
    }

    uint8_t *last = NULL;
    *prev_sep = 0;
    uint32_t lead = 0;
    while ((c = *p) != 0) {
        if (lead) {
            lead = 0;
            p++;
            continue;
        }
        if (GAME_VAR(uint8_t, ADDR(Codepage_LeadByteFlags) + c) & 4) {
            lead = 1;
            p++;
            continue;
        }
        lead = 0;
        if (c == '\\' || c == '/') {
            *prev_sep = (uint32_t)last;
            last = p;
        }
        p++;
    }

    if (lead || p[-1] == '\\' || p[-1] == '/') {
        /* the path ends with a separator: drop the whole last component instead of the filename */
        if (*prev_sep == 0)
            return 1;
        uint8_t *text = (uint8_t *)self->text;
        if (text != NULL && text[-1] != 0 && text[-1] != 0xff)
            CALL(String_Reserve, self, self->length, 0);
        text = (uint8_t *)self->text;
        if (text != NULL)
            text[-1] = 0xff;
        uint32_t end = 0;
        text = (uint8_t *)self->text;
        if (text != NULL)
            end = (uint32_t)text + self->length;
        p = (uint8_t *)(uintptr_t)*prev_sep + 1;
        CALL(String_Freeze, self);
        uint32_t pos = (p != NULL) ? (uint32_t)(p - (uint8_t *)self->text) : 0;
        if (end != 0)
            end -= (uint32_t)p;
        if (self->length < pos)
            CALL(String_ThrowOutOfRange);
        CALL(Str_Unshare, self);
        uint32_t len = self->length;
        uint32_t avail = len - pos;
        if (avail < end)
            end = avail;
        if (end != 0) {
            uint8_t *base = (uint8_t *)self->text;
            CALL(Mem_MoveBytes, base + pos, base + end + pos, len - end - pos);
            uint32_t new_len = self->length - end;
            if ((uint8_t)CALL(String_Reserve, self, new_len, 0) != 0) {
                base = (uint8_t *)self->text;
                self->length = new_len;
                base[new_len] = 0;
            }
        }
        return 0;
    }
    if (last == NULL) {
        /* no separator anywhere: make it a directory by appending a backslash */
        uint32_t len = self->length;
        if (String_NoPosition - len <= 1)
            CALL(String_ThrowLengthError);
        uint32_t new_len = self->length + 1;
        if ((uint8_t)CALL(String_Reserve, self, new_len, 0) != 0) {
            uint8_t *base = (uint8_t *)self->text;
            base[self->length] = '\\';
            base = (uint8_t *)self->text;
            self->length = new_len;
            base[new_len] = 0;
        }
        return 0;
    }
    uint8_t *text = (uint8_t *)self->text;
    if (text != NULL && text[-1] != 0 && text[-1] != 0xff)
        CALL(String_Reserve, self, self->length, 0);
    text = (uint8_t *)self->text;
    if (text != NULL)
        text[-1] = 0xff;
    uint32_t end = 0;
    text = (uint8_t *)self->text;
    if (text != NULL)
        end = (uint32_t)text + self->length;
    last += 1;
    CALL(String_Freeze, self);
    uint32_t pos = (last != NULL) ? (uint32_t)(last - (uint8_t *)self->text) : 0;
    if (end == 0)
        CALL(String_Erase, self, pos, 0);
    else
        CALL(String_Erase, self, pos, end - (uint32_t)last);
    return 0;
}
