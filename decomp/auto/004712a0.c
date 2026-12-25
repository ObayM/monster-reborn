#include "../decomp.h"

/* Gets the file-name part after the last slash/backslash up to the last dot, replaces the string with it, and returns its start index. */
GAME_FN(0x4712a0, STDCALL, uint32_t, Str_ExtractFilename, (uint32_t self)) {
    uint8_t local_str[16];
    uint32_t len;
    uint32_t dot, slash, idx;
    uint32_t sub_ptr, sub_len, limit, min_len;
    uint32_t end, n, pos, saved_pos;

    len = *(uint32_t *)(uintptr_t)(self + 8);
    if ((int32_t)len <= 0) {
        return 0;
    }

    dot = 0;
    slash = 0;
    idx = 0;

    for (;;) {
        uint8_t c;
        uint32_t data;

        if (len < idx || (data = *(uint32_t *)(uintptr_t)(self + 4)) == 0) {
            c = *(uint8_t *)(uintptr_t)ADDR(String_Empty);
        } else {
            uint8_t ref;
            ref = *(uint8_t *)(uintptr_t)(data - 1);
            if (ref != 0 && ref != 0xff) {
                CALL(StrBuf_Reserve, self, len, 0);
            }
            data = *(uint32_t *)(uintptr_t)(self + 4);
            if (data != 0) {
                *(uint8_t *)(uintptr_t)(data - 1) = 0xff;
            }
            c = *(uint8_t *)(uintptr_t)(data + idx);
        }

        if (c == '.') {
            dot = idx;
        } else if (c == '/' || c == '\\') {
            slash = idx;
        }

        len = *(uint32_t *)(uintptr_t)(self + 8);
        idx = idx + 1;
        if ((int32_t)len <= (int32_t)idx) {
            break;
        }
    }

    if (slash == 0) {
        return 0;
    }

    if ((int32_t)slash < (int32_t)dot) {
        end = dot;
    } else {
        end = len;
    }
    n = end - slash - 1;
    pos = slash + 1;
    saved_pos = pos;

    sub_ptr = CALL(String_Substr, self, (uint32_t)(uintptr_t)local_str, pos, n);
    sub_len = *(uint32_t *)(uintptr_t)(sub_ptr + 8);
    limit = String_NoPosition;
    min_len = sub_len;
    if (limit < min_len) {
        min_len = limit;
    }

    if (self == sub_ptr) {
        CALL(String_Erase, self, min_len, limit);
        CALL(String_Erase, self, 0, 0);
    } else {
        int shallow = 0;
        if (min_len != 0 && min_len == sub_len) {
            uint32_t sd = *(uint32_t *)(uintptr_t)(sub_ptr + 4);
            if (sd == 0) {
                sd = ADDR(String_Empty);
            }
            if (*(uint8_t *)(uintptr_t)(sd - 1) < 0xfe) {
                uint32_t d;
                uint32_t sl;
                uint32_t sc;
                CALL(RefString_Release, self, 1);
                d = *(uint32_t *)(uintptr_t)(sub_ptr + 4);
                if (d == 0) {
                    d = ADDR(String_Empty);
                }
                *(uint32_t *)(uintptr_t)(self + 4) = d;
                sl = *(uint32_t *)(uintptr_t)(sub_ptr + 8);
                *(uint32_t *)(uintptr_t)(self + 8) = sl;
                sc = *(uint32_t *)(uintptr_t)(sub_ptr + 0xc);
                *(uint32_t *)(uintptr_t)(self + 0xc) = sc;
                *(uint8_t *)(uintptr_t)(d - 1) = (uint8_t)(*(uint8_t *)(uintptr_t)(d - 1) + 1);
                shallow = 1;
            }
        }
        if (!shallow) {
            uint32_t res;
            res = CALL(StrBuf_Reserve, self, min_len, 1);
            if ((res & 0xff) != 0) {
                uint32_t src, dst, cnt, dw, k;
                src = *(uint32_t *)(uintptr_t)(sub_ptr + 4);
                if (src == 0) {
                    src = ADDR(String_Empty);
                }
                dst = *(uint32_t *)(uintptr_t)(self + 4);
                cnt = min_len;
                dw = cnt >> 2;
                for (k = 0; k < dw; k++) {
                    *(uint32_t *)(uintptr_t)(dst + k * 4) = *(uint32_t *)(uintptr_t)(src + k * 4);
                }
                for (k = dw * 4; k < cnt; k++) {
                    *(uint8_t *)(uintptr_t)(dst + k) = *(uint8_t *)(uintptr_t)(src + k);
                }
                {
                    uint32_t dptr;
                    dptr = *(uint32_t *)(uintptr_t)(self + 4);
                    *(uint32_t *)(uintptr_t)(self + 8) = min_len;
                    *(uint8_t *)(uintptr_t)(dptr + min_len) = 0;
                }
            }
        }
    }

    {
        uint32_t lp;
        lp = *(uint32_t *)(uintptr_t)((uint32_t)(uintptr_t)local_str + 4);
        if (lp != 0) {
            uint8_t *rp = (uint8_t *)(uintptr_t)(lp - 1);
            uint8_t r = *rp;
            if (r != 0 && r != 0xff) {
                *rp = (uint8_t)(r - 1);
            } else {
                CALL(Mem_Free, (uint32_t)(uintptr_t)rp);
            }
        }
    }

    return saved_pos;
}
