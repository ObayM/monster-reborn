#include "../types/font.h"

/* assigns the font's face name, the ref-counted string at font+0x28, from another string object */
GAME_FN(0x544e00, THISCALL, void, Font_SetFace, (Font *font, String *source)) {
    String *self = &font->face;

    uint32_t sourceLen = source->length;
    uint8_t *sourceText = (uint8_t *)source->text;
    uint8_t *sourceName = sourceText ? sourceText : (uint8_t *)ADDR(String_Empty);
    uint32_t selfLen = self->length;
    uint8_t *selfText = (uint8_t *)self->text;

    /* nothing to do when the text is already the same */
    uint32_t common = selfLen < sourceLen ? selfLen : sourceLen;
    int order = 0;
    for (uint32_t i = 0; i < common; i++) {
        uint8_t a = selfText[i];
        uint8_t b = sourceName[i];
        if (a != b) {
            order = a < b ? -1 : 1;
            break;
        }
    }

    if (order == 0 && selfLen == sourceLen) {
        return;
    }

    uint32_t noPos = String_NoPosition;
    uint32_t count = sourceLen;
    if (noPos < count) count = noPos;

    if (self == source) {
        /* assigning from itself: keep the first count characters and drop the rest */
        if (self->length < count) {
            CALL(String_ThrowOutOfRange);
        }
        CALL(Str_Unshare, self);
        uint32_t left = self->length - count;
        uint32_t move = left < noPos ? left : noPos;
        if (move != 0) {
            uint8_t *text = (uint8_t *)self->text;
            uint32_t tail = left - move;
            CALL(Mem_MoveBytes, text + count, text + count + move, tail);
            uint32_t newLen = self->length - move;
            if ((CALL(String_Reserve, self, newLen, 0) & 0xff) != 0) {
                CALL(String_SetLength, self, newLen);
            }
        }
        CALL(Str_Unshare, self);
        return;
    }

    if (count != 0 && count == sourceLen) {
        uint8_t *sharedText = sourceText ? sourceText : (uint8_t *)ADDR(String_Empty);
        if (sharedText[-1] < 0xfe) {
            /* the source text can be shared: let go of ours and take over its pointer */
            uint8_t *oldText = (uint8_t *)self->text;
            if (oldText != 0) {
                uint8_t refs = oldText[-1];
                if (refs == 0 || refs == 0xff) {
                    CALL(Mem_Free, oldText - 1);
                } else {
                    oldText[-1] = (uint8_t)(refs - 1);
                }
            }
            self->text = NULL;
            self->length = 0;
            self->room = 0;
            uint8_t *shared = (uint8_t *)source->text;
            if (shared == 0) shared = (uint8_t *)ADDR(String_Empty);
            self->text = (char *)shared;
            self->length = source->length;
            self->room = source->room;
            shared[-1] = (uint8_t)(shared[-1] + 1);
            return;
        }
    }

    if ((CALL(String_Reserve, self, count, 1) & 0xff) != 0) {
        uint8_t *src = (uint8_t *)source->text;
        if (src == 0) src = (uint8_t *)ADDR(String_Empty);
        uint8_t *dst = (uint8_t *)self->text;
        uint32_t words = count >> 2;
        for (uint32_t i = 0; i < words; i++) {
            *(uint32_t *)(dst + i * 4) = *(uint32_t *)(src + i * 4);
        }
        uint32_t copied = words * 4;
        uint32_t tail = count & 3;
        for (uint32_t i = 0; i < tail; i++) {
            dst[copied + i] = src[copied + i];
        }
        CALL(String_SetLength, self, count);
    }
}
