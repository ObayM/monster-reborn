#include "../types/std.h"

/* copies the wrapper's refcounted string into out, truncating to a global length limit and sharing the buffer when untruncated */
typedef struct GameStr GameStr;
struct GameStr {
    uint8_t flag;      /* 0x00 */
    uint8_t pad[3];    /* 0x01 */
    uint8_t *buf;      /* 0x04  NUL-terminated; buf[-1] is refcount, NULL means static empty String_Empty */
    uint32_t len;      /* 0x08 */
    uint32_t cap;      /* 0x0c */
};
_Static_assert(offsetof(GameStr, flag) == 0 && offsetof(GameStr, buf) == 4 &&
               offsetof(GameStr, len) == 8 && offsetof(GameStr, cap) == 0xc, "GameStr");

GAME_FN(0x48e5d0, THISCALL, GameStr *, Module_GetPath, (uint8_t *self, GameStr *out)) {
    GameStr *src = (GameStr *)(self + 8);
    uint32_t limit = String_NoPosition;

    out->flag = src->flag;
    String_Reset((String *)out);

    uint32_t src_len = src->len;
    uint32_t count = src_len;
    if (limit < count) {
        count = limit;
    }

    /* erasing from the string itself */
    if (out == src) {
        if (count != 0) {
            CALL(String_ThrowOutOfRange);
        }
        CALL(Str_Unshare, out);
        uint32_t tail = out->len - count;
        uint32_t kept = limit;
        if (tail < kept) {
            kept = tail;
        }
        if (kept != 0) {
            uint8_t *buf = out->buf;
            uint32_t new_len;
            CALL(Mem_MoveBytes, buf + count, buf + count + kept, tail - kept);
            new_len = out->len - kept;
            if ((CALL(String_Reserve, out, new_len, 0) & 0xff) != 0) {
                CALL(String_SetLength, out, new_len);
            }
        }
        CALL(Str_Unshare, out);
        return out;
    }

    /* the whole untruncated text: just share its buffer while the refcount allows it */
    if (count != 0 && count == src_len) {
        uint8_t *text = (uint8_t *)String_Text((String *)src);
        if (text[-1] < 0xfe) {
            uint8_t *shared;
            CALL(String_Tidy, out, 1);
            shared = (uint8_t *)String_Text((String *)src);
            out->buf = shared;
            out->len = src->len;
            out->cap = src->cap;
            shared[-1] = shared[-1] + 1;
            return out;
        }
    }

    if ((CALL(String_Reserve, out, count, 1) & 0xff) != 0) {
        uint8_t *text = (uint8_t *)String_Text((String *)src);
        uint8_t *buf = out->buf;
        for (uint32_t i = 0; i < count; i++) {
            buf[i] = text[i];
        }
        buf = out->buf;
        out->len = count;
        buf[count] = 0;
    }
    return out;
}
