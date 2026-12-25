#include "../types/std.h"

/* string assign(const string &other): assigns into the string subobject at this+4, e.g. a Font's text */
GAME_FN(0x544f80, THISCALL, void, String_Assign, (uint8_t *self, String *other)) {
    uint32_t npos = String_NoPosition;
    String *target = (String *)(self + 4);
    uint32_t olen = other->length;
    uint32_t n = olen;
    if (npos < n) n = npos;

    if (target == other) {
        if (target->length < n) {
            CALL(String_ThrowOutOfRange);
        }
        CALL(Str_Unshare, target);
        uint32_t rest = target->length - n;
        uint32_t keep = npos;
        if (rest < keep) keep = rest;
        if (keep != 0) {
            char *base = target->text + n;
            CALL(Mem_MoveBytes, base, base + keep, rest - keep);
            uint32_t newlen = target->length - keep;
            if ((uint8_t)CALL(String_Reserve, target, newlen, 0)) {
                CALL(String_SetLength, target, newlen);
            }
        }
        CALL(Str_Unshare, target);
        return;
    }

    if (n != 0 && n == olen) {
        uint8_t *shared = (uint8_t *)other->text;
        if (shared == NULL) shared = (uint8_t *)&String_Empty;
        if (shared[-1] < 0xfe) {
            uint8_t *old = (uint8_t *)target->text;
            if (old != NULL) {
                uint8_t c = old[-1];
                if (c == 0 || c == 0xff) {
                    CALL(Mem_Free, old - 1);
                } else {
                    old[-1] = (uint8_t)(c - 1);
                }
            }
            String_Reset(target);
            shared = (uint8_t *)other->text;
            if (shared == NULL) shared = (uint8_t *)&String_Empty;
            target->text = (char *)shared;
            target->length = other->length;
            target->room = other->room;
            uint8_t count = shared[-1];
            shared[-1] = (uint8_t)(count + 1);
            return;
        }
    }

    if ((uint8_t)CALL(String_Reserve, target, n, 1)) {
        const uint8_t *src = (const uint8_t *)other->text;
        if (src == NULL) src = (const uint8_t *)&String_Empty;
        uint8_t *dst = (uint8_t *)target->text;
        for (uint32_t i = 0; i < n; i++) dst[i] = src[i];
        uint8_t *buf = (uint8_t *)target->text;
        target->length = n;
        buf[n] = 0;
    }
}
