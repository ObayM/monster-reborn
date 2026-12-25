#include "../decomp.h"

/* builds a string from a C string plus a substring of another string object into the hidden return object */
typedef struct GameString GameString;
struct GameString {
    uint8_t tag;         /* 0x00 */
    uint8_t pad[3];      /* 0x01 */
    uint32_t data;       /* 0x04 */
    uint32_t len;        /* 0x08 */
    uint32_t cap;        /* 0x0c */
};
_Static_assert(sizeof(GameString) == 0x10 &&
               offsetof(GameString, tag) == 0 &&
               offsetof(GameString, data) == 4 &&
               offsetof(GameString, len) == 8 &&
               offsetof(GameString, cap) == 0xc, "GameString");

GAME_FN(0x492990, CDECLCALL, uint32_t, String_ConcatCStrString, (uint32_t out_addr, uint32_t src_addr, uint32_t rhs_addr)) {
    GameString *out = (GameString *)out_addr;
    GameString *rhs = (GameString *)rhs_addr;
    uint8_t *src = (uint8_t *)src_addr;
    GameString tmp;
    uint32_t len;
    uint32_t rhs_len;

    tmp.tag = (uint8_t)src_addr;

    len = 0;
    while (src[len] != 0) {
        ++len;
    }

    tmp.data = 0;
    tmp.len = 0;
    tmp.cap = 0;

    if ((uint8_t)CALL(String_Reserve, &tmp, len, 1)) {
        uint32_t *d = (uint32_t *)tmp.data;
        const uint32_t *s = (const uint32_t *)src;
        uint32_t n = len >> 2;
        while (n != 0) {
            *d++ = *s++;
            --n;
        }
        uint8_t *d8 = (uint8_t *)d;
        const uint8_t *s8 = (const uint8_t *)s;
        n = len & 3;
        while (n != 0) {
            *d8++ = *s8++;
            --n;
        }
        CALL(String_SetLength, &tmp, len);
    }

    rhs_len = rhs->len;

    if ((uint32_t)(0xffffffffu - tmp.len) <= rhs_len) {
        CALL(String_ThrowLengthError);
    }

    if (rhs_len > 0) {
        uint32_t new_len = tmp.len + rhs_len;
        if ((uint8_t)CALL(String_Reserve, &tmp, new_len, 0)) {
            uint32_t saddr = rhs->data;
            uint32_t *d;
            const uint32_t *s;
            uint32_t n;
            uint8_t *d8;
            const uint8_t *s8;
            uint8_t *tail;

            if (saddr == 0) {
                saddr = ADDR(String_Empty);
            }

            d = (uint32_t *)(tmp.data + tmp.len);
            s = (const uint32_t *)saddr;
            n = rhs_len >> 2;
            while (n != 0) {
                *d++ = *s++;
                --n;
            }
            d8 = (uint8_t *)d;
            s8 = (const uint8_t *)s;
            n = rhs_len & 3;
            while (n != 0) {
                *d8++ = *s8++;
                --n;
            }

            tail = (uint8_t *)tmp.data;
            tmp.len = new_len;
            tail[new_len] = 0;
        }
    }

    out->tag = tmp.tag;
    out->data = 0;
    out->len = 0;
    out->cap = 0;

    CALL(String_AssignSub, out, &tmp, 0, String_NoPosition);

    if (tmp.data != 0) {
        uint8_t *hdr = (uint8_t *)tmp.data - 1;
        uint8_t ref = *hdr;
        if (ref != 0 && ref != 0xff) {
            *hdr = (uint8_t)(ref - 1);
        } else {
            CALL(Mem_Free, hdr);
        }
    }

    return out_addr;
}
