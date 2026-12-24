#include "../decomp.h"

/* Converts the first multibyte character of a string to UTF-16, with validation */
GAME_FN(0x5ce48f, CDECLCALL, uint32_t, ConvertCharToWide_5ce48f, (uint16_t *out, const uint8_t *in, uint32_t inLen)) {
    uint8_t b;
    uint32_t v, tbl, rc, p;

    if (in == NULL || inLen == 0) return 0;

    b = *in;
    if (b == 0) {
        if (out != NULL) *out = 0;
        return 0;
    }

    if (GAME_VAR(uint32_t, 0xa539dc) == 0) {
        if (out != NULL) *out = (uint16_t)b;
        return 1;
    }

    tbl = GAME_VAR(uint32_t, 0x5f0fe8);
    if ((*(uint8_t *)(tbl + (uint32_t)b * 2u + 1u) & 0x80u) == 0) {
        rc = CALL_STD(GAME_VAR(uint32_t, 0x5da1f4),
                      GAME_VAR(uint32_t, 0xa539ec), 9u,
                      in, 1, out, (out != NULL) ? 1u : 0u);
        if (rc != 0) return 1;
        goto fail;
    }

    v = GAME_VAR(uint32_t, 0x5f11f4);
    if ((int32_t)v > 1) {
        if ((int32_t)inLen < (int32_t)v) goto fail;
        rc = CALL_STD(GAME_VAR(uint32_t, 0x5da1f4),
                      GAME_VAR(uint32_t, 0xa539ec), 9u,
                      in, v, out, (out != NULL) ? 1u : 0u);
        v = GAME_VAR(uint32_t, 0x5f11f4);
        if (rc != 0) return v;
    }

    if (inLen < v) goto fail;
    if (in[1] != 0) return v;

fail:
    p = CALL_CDECL(0x5c8513);
    *(uint32_t *)p = 0x2a;
    return 0xffffffffu;
}
