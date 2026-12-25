#include "../decomp.h"

/* Deck/duel mode dispatcher: sets mode globals, builds a std::string argument and calls the per-mode handlers */
GAME_FN(0x44bee0, CDECLCALL, uint32_t, Deck_ModeDispatch, (uint32_t mode, uint32_t arg)) {
    uint8_t *self = GAME_VAR(uint8_t *, 0x5f3248);
    uint32_t result = 0;
    uint32_t s[4];
    uint32_t tmp[4];
    uint32_t dummy = 0;
    uint32_t r, len;
    const char *name = (const char *)STR(0x5eb6dc, "deck.ydc");

    GAME_VAR(uint32_t, Duel_Mode) = mode;
    GAME_VAR(uint32_t, Duel_Version) = CALL(sub_40f2e0);
    if (mode > 7) return result;

    switch (mode) {
    case 0:
    case 1: {
        uint32_t i;
        GAME_VAR(uint8_t, 0x5f325a) = 0;
        GAME_VAR(uint8_t, 0x5f3259) = 0;
        GAME_VAR(uint8_t, 0x5f3258) = 0;
        GAME_VAR(uint8_t, 0x5f325b) = 1;
        *(uint8_t *)&s[0] = (uint8_t)arg;
        CALL(RefString_Release, s, 0);
        len = 0;
        while (name[len] != 0) len++;
        if ((uint8_t)CALL(StrBuf_Reserve, s, len, 1)) {
            uint8_t *dst = (uint8_t *)s[1];
            for (i = 0; i < len; i++) dst[i] = ((const uint8_t *)name)[i];
            CALL(sub_402960, s, len);
        }
        r = CALL(sub_44aa00, self, s[0], s[1], s[2], s[3]);
        if (r != 0) return r;
        CALL(String_Construct, s, arg, &dummy);
        result = CALL(sub_44a920, self, 1, s[0], s[1], s[2], s[3], 0);
        GAME_VAR(uint32_t, 0x5f3288) = 1;
        GAME_VAR(uint32_t, 0x5f3290) = CALL(Time_GetLocal, 0);
        FIELD(uint32_t, self, 0x88) = 0;
        FIELD(uint8_t, self, 0x8c) = 0;
        CALL(Buffer_Reset, (uint32_t)(self + 0x14));
        CALL(Vec16_Erase, (uint32_t)(self + 4), FIELD(uint32_t, self, 8), FIELD(uint32_t, self, 0xc));
        return result;
    }
    case 2: {
        uint32_t v;
        GAME_VAR(uint8_t, 0x5f325b) = (uint8_t)(GAME_VAR(uint8_t, 0x5f325b) + 1);
        GAME_VAR(uint32_t, Duel_Mode) = 1;
        GAME_VAR(uint32_t, 0x5f3288) = 1;
        GAME_VAR(uint32_t, 0x5f3290) = CALL(Time_GetLocal, 0);
        FIELD(uint32_t, self, 0x88) = 0;
        FIELD(uint8_t, self, 0x8c) = 0;
        CALL(Buffer_Reset, (uint32_t)(self + 0x14));
        v = CALL(NodeRange_Copy, FIELD(uint32_t, self, 0xc), FIELD(uint32_t, self, 0xc), FIELD(uint32_t, self, 8));
        CALL_THIS(AT_Array_DestroyRange, (uint32_t)(self + 4), v, FIELD(uint32_t, self, 0xc));
        FIELD(uint32_t, self, 0xc) = v;
        return result;
    }
    case 3: {
        uint32_t i;
        GAME_VAR(uint8_t, 0x5f325a) = 0;
        GAME_VAR(uint8_t, 0x5f3259) = 0;
        GAME_VAR(uint8_t, 0x5f3258) = 0;
        GAME_VAR(uint8_t, 0x5f325b) = 1;
        if (CALL(sub_4834c0) == 0) {
            *(uint8_t *)&s[0] = (uint8_t)(uint32_t)(uintptr_t)s;
            CALL(RefString_Release, s, 0);
            len = 0;
            while (name[len] != 0) len++;
            if ((uint8_t)CALL(StrBuf_Reserve, s, len, 1)) {
                uint8_t *dst = (uint8_t *)s[1];
                for (i = 0; i < len; i++) dst[i] = ((const uint8_t *)name)[i];
                s[2] = len;
                ((uint8_t *)s[1])[len] = 0;
            }
            r = CALL(sub_44aa00, self, s[0], s[1], s[2], s[3]);
            result = r;
            if (r != 0) return r;
        }
        GAME_VAR(uint32_t, 0x5f3288) = CALL(sub_444210);
        GAME_VAR(uint32_t, 0x5f3290) = CALL(Time_GetLocal, 0);
        self = GAME_VAR(uint8_t *, 0x5f3248);
        FIELD(uint32_t, self, 0x88) = 0;
        FIELD(uint8_t, self, 0x8c) = 0;
        CALL(Buffer_Reset, (uint32_t)(self + 0x14));
        {
            uint32_t first = FIELD(uint32_t, self, 8);
            uint32_t end = FIELD(uint32_t, self, 0xc);
            uint32_t p;
            if (first != end) {
                p = first;
                do {
                    uint32_t vt = *(uint32_t *)p;
                    CALL_THIS(*(uint32_t *)vt, p, 0);
                    p += 0x10;
                } while (p != end);
            }
            FIELD(uint32_t, self, 0xc) = first;
        }
        return result;
    }
    case 4:
    case 5:
    case 6:
        CALL(String_Construct, s, arg, &dummy);
        r = CALL(sub_44b100, self, s[0], s[1], s[2], s[3], 1);
        return r;
    case 7: {
        uint32_t obj, data, i;
        uint32_t *src, *dst;
        GAME_VAR(uint8_t, 0x5f325a) = 0;
        GAME_VAR(uint8_t, 0x5f3259) = 0;
        GAME_VAR(uint8_t, 0x5f3258) = 0;
        GAME_VAR(uint8_t, 0x5f325b) = 1;
        obj = CALL(MegeFileName_Build, tmp, 0);
        data = CALL(Object_GetData_44e050, obj);
        CALL(String_Construct, s, data, &dummy);
        r = CALL(sub_44a920, self, 1, s[0], s[1], s[2], s[3], 0);
        CALL(RefString_Release, tmp, 1);
        if (r != 0) return r;
        src = (uint32_t *)0xa54f42;
        dst = (uint32_t *)Deck_Main;
        for (i = 0; i < 0x38; i++) dst[i] = src[i];
        *(uint16_t *)(Deck_Main + 0xe0) = *(uint16_t *)(0xa54f42 + 0xe0);
        CALL(String_Construct, s, arg, &dummy);
        result = CALL(sub_44a920, self, 1, s[0], s[1], s[2], s[3], 0);
        if (result != 0) return result;
        GAME_VAR(uint32_t, 0x5f3288) = CALL(Rand_Range, 2);
        GAME_VAR(uint32_t, 0x5f328c) = CALL(Rand_Range, 2);
        GAME_VAR(uint32_t, 0x5f3290) = CALL(Time_GetLocal, 0);
        FIELD(uint32_t, self, 0x88) = 0;
        FIELD(uint8_t, self, 0x8c) = 0;
        CALL(Buffer_Reset, (uint32_t)(self + 0x14));
        CALL(Vec16_Erase, (uint32_t)(self + 4), FIELD(uint32_t, self, 8), FIELD(uint32_t, self, 0xc));
        return result;
    }
    }
    return result;
}
