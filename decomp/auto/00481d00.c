#include "../decomp.h"

/* returns the result of List_LoadFromFile after replacing '?' handling: finds '?' in this+0x7c, writes two marker bytes there and calls List_LoadFromFile with string copies; then releases the by-value string argument */
static uint8_t *Str_WritableSlot_481d00(uint8_t *s, uint32_t pos) {
    uint32_t len = FIELD(uint32_t, s, 8);
    uint8_t *p = FIELD(uint8_t *, s, 4);
    if (len < pos || p == NULL) {
        return (uint8_t *)String_Empty;
    }
    uint8_t c = p[-1];
    if (c != 0 && c != 0xff) {
        CALL(StrBuf_Reserve, s, len, 0);
    }
    p = FIELD(uint8_t *, s, 4);
    if (p != NULL) {
        p[-1] = 0xff;
    }
    return FIELD(uint8_t *, s, 4) + pos;
}

GAME_FN(0x481d00, THISCALL, uint32_t, sub_481d00, (uint8_t *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    uint8_t *s = self + 0x7c;
    uint32_t *str = STACK_ARGS(uint32_t, 0);   /* the by-value string */
    uint32_t tmp[4];
    uint8_t ch;
    uint32_t pos, ret;
    uint8_t *p;

    CALL(String_AssignSub, s, str, 0, GAME_VAR(uint32_t, String_NoPosition));

    ch = 0x3f;
    pos = CALL(String_Find, s, &ch, 0, 1);
    ret = (uint32_t)(uintptr_t)self;

    if (pos != GAME_VAR(uint32_t, String_NoPosition)) {
        p = Str_WritableSlot_481d00(s, pos);
        *p = GAME_VAR(uint8_t, 0x5f33f5);
    }

    *(uint8_t *)tmp = *s; tmp[1] = 0; tmp[2] = 0; tmp[3] = 0;
    CALL(String_AssignSub, tmp, s, 0, GAME_VAR(uint32_t, String_NoPosition));
    ret = CALL(List_LoadFromFile, self, tmp[0], tmp[1], tmp[2], tmp[3]);

    if (pos != GAME_VAR(uint32_t, String_NoPosition) && ret != 0) {
        uint8_t v;
        p = Str_WritableSlot_481d00(s, pos);
        v = GAME_VAR(uint8_t, 0x5f33f4);
        *p = v;
        *(uint8_t *)tmp = *s; tmp[1] = 0; tmp[2] = 0; tmp[3] = 0;
        CALL(String_AssignSub, tmp, s, 0, GAME_VAR(uint32_t, String_NoPosition));
        ret = CALL(List_LoadFromFile, self, tmp[0], tmp[1], tmp[2], tmp[3]);
    }

    CALL(Path_StripFileName, s);

    uint32_t buf = str[1];
    if (buf != 0) {
        uint8_t c = *(uint8_t *)(buf - 1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, buf - 1);
        } else {
            *(uint8_t *)(buf - 1) = (uint8_t)(c - 1);
        }
    }
    return ret;
}
