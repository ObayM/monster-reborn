#include "../types/std.h"

/* creates an HKLM registry key from string-derived subkey components, releasing refcounted temp buffers */
static void Release(uint32_t text) {
    uint8_t *users = (uint8_t *)text - 1;
    uint8_t count = *users;
    if (count == 0 || count == 0xff) CALL(Mem_Free, (uint32_t)users);
    else *users = (uint8_t)(count - 1);
}

static void CopyBytes(uint8_t *dst, const uint8_t *src, uint32_t n) {
    while (n != 0) {
        *dst++ = *src++;
        n--;
    }
}

/* appends a separator and the suffix to the path, creates that key under HKLM and writes its handle out */
GAME_FN(0x481ff0, THISCALL, int32_t, Registry_CreateKey,
        (String *path, uint32_t a, uint32_t suffix, uint32_t suffix_len, uint32_t b, uint32_t out_key)) {
    uint8_t *fr = (uint8_t *)guest_frame();
    String *subkey = (String *)(fr + 0x1c);
    uint8_t alloc = path->alloc;
    uint32_t status;

    /* SECURITY_ATTRIBUTES: length, descriptor, inherit */
    *(uint32_t *)(fr + 0x10) = 0xc;
    *(uint32_t *)(fr + 0x14) = 0;
    *(uint32_t *)(fr + 0x18) = 1;
    subkey->alloc = alloc;

    CALL(String_Tidy, subkey, 0);
    CALL(String_AssignSub, subkey, path, 0, String_NoPosition);

    if (*(suffix != 0 ? (const uint8_t *)suffix : (const uint8_t *)ADDR(String_Empty)) != 0) {
        const uint8_t *lit = (const uint8_t *)ADDR(Path_Backslash);
        uint32_t len = 0;
        while (lit[len] != 0) len++;

        {
            uint32_t cap = String_NoPosition;
            uint32_t cur = subkey->length;
            if ((uint32_t)(cap - cur) <= len) {
                CALL(String_ThrowLengthError);
            }
        }
        if (len != 0) {
            uint32_t cur = subkey->length;
            uint32_t newlen = cur + len;
            if ((CALL(String_Reserve, subkey, newlen, 0) & 0xff) != 0) {
                uint32_t cur2 = subkey->length;
                uint8_t *data = (uint8_t *)subkey->text;
                CopyBytes(data + cur2, lit, len);
                data = (uint8_t *)subkey->text;
                subkey->length = newlen;
                data[newlen] = 0;
            }
        }

        {
            uint32_t dat = String_NoPosition;
            uint32_t cnt = dat;
            if (suffix_len < dat) cnt = suffix_len;
            {
                uint32_t cur = subkey->length;
                if ((uint32_t)(dat - cur) <= cnt) {
                    CALL(String_ThrowLengthError);
                }
            }
            if (cnt != 0) {
                uint32_t cur = subkey->length;
                uint32_t newlen = cur + cnt;
                if ((CALL(String_Reserve, subkey, newlen, 0) & 0xff) != 0) {
                    uint32_t cur2 = subkey->length;
                    uint8_t *data = (uint8_t *)subkey->text;
                    const uint8_t *src = (suffix != 0) ? (const uint8_t *)suffix : (const uint8_t *)ADDR(String_Empty);
                    CopyBytes(data + cur2, src, cnt);
                    CALL(String_SetLength, subkey, newlen);
                }
            }
        }
    }

    {
        uint32_t text = (uint32_t)subkey->text;
        uint32_t name = (text != 0) ? text : ADDR(String_Empty);
        status = WIN32(RegCreateKeyExA,
                          0x80000002u, name, 0, 0, 0, 0xf003f,
                          (uint32_t)(fr + 0x10), out_key, (uint32_t)(fr + 0x0c));
    }

    {
        uint32_t text = (uint32_t)subkey->text;
        if (text != 0) Release(text);
    }
    String_Reset(subkey);

    if (suffix != 0) Release(suffix);

    return (int32_t)status;
}
