#include "../decomp.h"

/* Janken minigame state init: loads janken text, sets up layout fields, and builds two text objects */
typedef struct JStr {
    uint8_t alloc;      /* 0x00 */
    uint8_t pad[3];
    uint32_t ptr;       /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t cap;       /* 0x0c */
} JStr;

GAME_FN(0x45e670, THISCALL, void, Janken_Init, (uint8_t *self)) {
    uint8_t j1, j2;
    uint32_t A[4], B[4], C[4];
    JStr X;
    uint8_t *p;
    uint32_t r, w;
    uint32_t *q;
    uint8_t *obj;

    p = FIELD(uint8_t *, self, 0xc);
    CALL(KeyBindings_IgnoreUntilUpdate, p + 0x410);
    p = FIELD(uint8_t *, self, 0xc);
    CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, p, 0x248), 0x18), p + 0x248);

    uint32_t a = CALL(String_Construct, A, STR(0x5ebefc, "janken/janken.txt"), &j1);
    uint32_t b = CALL(String_Construct, B, STR(0x5eb5e0, "Mege/y/"), &j2);
    CALL(String_Concat, C, b, a);
    CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, self, 0x10), 0), self + 0x10, C[0], C[1], C[2], C[3]);
    CALL(String_Tidy, B, 1);
    CALL(String_Tidy, A, 1);

    FIELD(uint32_t, self, 0xe8) = 0;
    FIELD(uint32_t, self, 0xec) = 0xc8;
    FIELD(uint32_t, self, 0xf0) = 0x258;
    FIELD(uint32_t, self, 0xf4) = 0x32;
    FIELD(uint32_t, self, 0xf8) = 0xfa;
    FIELD(uint32_t, self, 0xfc) = 0x15e;
    FIELD(uint32_t, self, 0x100) = 0x226;

    obj = (uint8_t *)CALL(ImageList_Get, self + 0x10, 0x19);
    CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, obj, 0), 0x38), obj, self + 0xe0, self + 0xe4);

    FIELD(uint32_t, self, 0xbc) = 0;
    r = CALL(Random_Next, ADDR(Rand_Twister));
    w = FIELD(uint32_t, self, 0xe0);
    FIELD(uint32_t, self, 0xd4) = 0;
    FIELD(uint32_t, self, 0xac) = ((r % 3 + 5) * w) << 8;
    FIELD(uint32_t, self, 0xb4) = (w * 5) << 8;
    FIELD(uint32_t, self, 0xc8) = 0xffffffff;
    FIELD(uint32_t, self, 0xc4) = 0xffffffff;
    FIELD(uint32_t, self, 0xa4) = 0;
    FIELD(uint32_t, self, 0xcc) = 0xffffffff;
    FIELD(uint32_t, self, 0xd8) = 0xffffffff;
    FIELD(uint8_t, self, 0xdc) = 0;
    CALL(Sound_Play, 0x20000002, 0xf);

    {
        int ok = 0;
        uint32_t cnt = 0;
        uint32_t m = 0;
        if (CALL(Duel_IsMatch) != 0) {
            cnt = Match_DuelCount;
            if (cnt > 1) {
                m = GAME_VAR(uint8_t, 0x5f3256 + cnt);
                if ((int32_t)m > 0 && (int32_t)m <= 2) ok = 1;
            }
        }
        if (ok) {
            int32_t ww = (int32_t)FIELD(uint32_t, self, 0xe0);
            int32_t t = 800 - ww;
            int32_t v;
            t = (t - (t >> 31)) >> 1;
            v = (int32_t)((uint32_t)(ww * 8 - ww - t) << 8);
            FIELD(uint32_t, self, 0x9c) = 0x190;
            FIELD(uint32_t, self, 0xd0) = (m - 1 != 0) ? 1 : 2;
            FIELD(uint32_t, self, 0xb4) = (uint32_t)v;
            FIELD(uint32_t, self, 0xac) = (uint32_t)v;
            FIELD(uint32_t, self, 0xc8) = 7;
            FIELD(uint32_t, self, 0xc4) = 7;
            r = CALL(Random_Next, ADDR(Rand_Twister));
            FIELD(uint32_t, self, 0xa0) = 6;
            FIELD(uint32_t, self, 0xd8) = r & 1;
        } else {
            if (CALL(Duel_IsNetGame) != 0) {
                uint8_t *b = self + 0x184;
                q = (uint32_t *)ADDR(Lan_MyNameText);
                do {
                    uint32_t s, len, i;
                    uint32_t v1 = CALL(Language_AdjustId, 1);
                    CALL(Font_SetFaceByIndex, b, v1);
                    CALL(Font_SetColor, b, 0xffff);
                    CALL(Font_SetShadowColor, b, 0xffffffff);
                    CALL(Font_SetWeight, b, 700);
                    CALL(Font_SetHeight, b, 0x12);
                    s = ADDR(String_Empty);
                    if (*q != 0) s = *q;
                    X.alloc = j2;
                    X.ptr = 0;
                    X.len = 0;
                    X.cap = 0;
                    len = 0;
                    while (((const uint8_t *)s)[len] != 0) len++;
                    if ((uint8_t)CALL(String_Reserve, &X, len, 1) != 0) {
                        for (i = 0; i < len; i++)
                            ((uint8_t *)X.ptr)[i] = ((const uint8_t *)s)[i];
                        CALL(String_SetLength, &X, len);
                    }
                    CALL(String_Assign, b, &X);
                    if (X.ptr != 0) {
                        uint8_t *rc = (uint8_t *)X.ptr - 1;
                        uint8_t c = *rc;
                        if (c == 0 || c == 0xff) {
                            CALL(Mem_Free, rc);
                        } else {
                            *rc = (uint8_t)(c - 1);
                        }
                    }
                    X.ptr = 0;
                    X.len = 0;
                    X.cap = 0;
                    CALL(TextSprite_Draw, b - 0x80);
                    q += 4;
                    b += 0xdc;
                } while ((int32_t)(uintptr_t)q < ADDR(Duel_Version));
            }
            FIELD(uint32_t, self, 0xa0) = 0;
        }
    }
    FIELD(uint32_t, self, 0xa8) = 0;
}
