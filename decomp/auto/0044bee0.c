#include "../decomp.h"

/* Deck/duel mode dispatcher: sets mode globals, builds a std::string argument and calls the per-mode handlers */
GAME_FN(0x44bee0, CDECLCALL, uint32_t, Deck_ModeDispatch_44bee0, (uint32_t mode, uint32_t arg)) {
    uint8_t *self = GAME_VAR(uint8_t *, 0x5f3248);
    uint32_t result = 0;
    uint32_t s[4];
    uint32_t tmp[4];
    uint32_t dummy = 0;
    uint32_t r, len;
    const char *name = (const char *)0x5eb6dc;

    GAME_VAR(uint32_t, 0x5f3294) = mode;
    GAME_VAR(uint32_t, 0x5f3284) = CALL_CDECL(0x40f2e0);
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
        CALL_THIS(0x402850, s, 0);
        len = 0;
        while (name[len] != 0) len++;
        if ((uint8_t)CALL_THIS(0x402980, s, len, 1)) {
            uint8_t *dst = (uint8_t *)s[1];
            for (i = 0; i < len; i++) dst[i] = ((const uint8_t *)name)[i];
            CALL_THIS(0x402960, s, len);
        }
        r = CALL_THIS(0x44aa00, self, s[0], s[1], s[2], s[3]);
        if (r != 0) return r;
        CALL_THIS(0x40e960, s, arg, &dummy);
        result = CALL_THIS(0x44a920, self, 1, s[0], s[1], s[2], s[3], 0);
        GAME_VAR(uint32_t, 0x5f3288) = 1;
        GAME_VAR(uint32_t, 0x5f3290) = CALL_CDECL(0x5c40b7, 0);
        FIELD(uint32_t, self, 0x88) = 0;
        FIELD(uint8_t, self, 0x8c) = 0;
        CALL_THIS(0x55d890, (uint32_t)(self + 0x14));
        CALL_THIS(0x477ea0, (uint32_t)(self + 4), FIELD(uint32_t, self, 8), FIELD(uint32_t, self, 0xc));
        return result;
    }
    case 2: {
        uint32_t v;
        GAME_VAR(uint8_t, 0x5f325b) = (uint8_t)(GAME_VAR(uint8_t, 0x5f325b) + 1);
        GAME_VAR(uint32_t, 0x5f3294) = 1;
        GAME_VAR(uint32_t, 0x5f3288) = 1;
        GAME_VAR(uint32_t, 0x5f3290) = CALL_CDECL(0x5c40b7, 0);
        FIELD(uint32_t, self, 0x88) = 0;
        FIELD(uint8_t, self, 0x8c) = 0;
        CALL_THIS(0x55d890, (uint32_t)(self + 0x14));
        v = CALL_CDECL(0x4793d0, FIELD(uint32_t, self, 0xc), FIELD(uint32_t, self, 0xc), FIELD(uint32_t, self, 8));
        CALL_THIS(0x478450, (uint32_t)(self + 4), v, FIELD(uint32_t, self, 0xc));
        FIELD(uint32_t, self, 0xc) = v;
        return result;
    }
    case 3: {
        uint32_t i;
        GAME_VAR(uint8_t, 0x5f325a) = 0;
        GAME_VAR(uint8_t, 0x5f3259) = 0;
        GAME_VAR(uint8_t, 0x5f3258) = 0;
        GAME_VAR(uint8_t, 0x5f325b) = 1;
        if (CALL_CDECL(0x4834c0) == 0) {
            *(uint8_t *)&s[0] = (uint8_t)(uint32_t)(uintptr_t)s;
            CALL_THIS(0x402850, s, 0);
            len = 0;
            while (name[len] != 0) len++;
            if ((uint8_t)CALL_THIS(0x402980, s, len, 1)) {
                uint8_t *dst = (uint8_t *)s[1];
                for (i = 0; i < len; i++) dst[i] = ((const uint8_t *)name)[i];
                s[2] = len;
                ((uint8_t *)s[1])[len] = 0;
            }
            r = CALL_THIS(0x44aa00, self, s[0], s[1], s[2], s[3]);
            result = r;
            if (r != 0) return r;
        }
        GAME_VAR(uint32_t, 0x5f3288) = CALL_CDECL(0x444210);
        GAME_VAR(uint32_t, 0x5f3290) = CALL_CDECL(0x5c40b7, 0);
        self = GAME_VAR(uint8_t *, 0x5f3248);
        FIELD(uint32_t, self, 0x88) = 0;
        FIELD(uint8_t, self, 0x8c) = 0;
        CALL_THIS(0x55d890, (uint32_t)(self + 0x14));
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
        CALL_THIS(0x40e960, s, arg, &dummy);
        r = CALL_THIS(0x44b100, self, s[0], s[1], s[2], s[3], 1);
        return r;
    case 7: {
        uint32_t obj, data, i;
        uint32_t *src, *dst;
        GAME_VAR(uint8_t, 0x5f325a) = 0;
        GAME_VAR(uint8_t, 0x5f3259) = 0;
        GAME_VAR(uint8_t, 0x5f3258) = 0;
        GAME_VAR(uint8_t, 0x5f325b) = 1;
        obj = CALL_CDECL(0x44bbe0, tmp, 0);
        data = CALL_THIS(0x44e050, obj);
        CALL_THIS(0x40e960, s, data, &dummy);
        r = CALL_THIS(0x44a920, self, 1, s[0], s[1], s[2], s[3], 0);
        CALL_THIS(0x402850, tmp, 1);
        if (r != 0) return r;
        src = (uint32_t *)0xa54f42;
        dst = (uint32_t *)0xa54e60;
        for (i = 0; i < 0x38; i++) dst[i] = src[i];
        *(uint16_t *)(0xa54e60 + 0xe0) = *(uint16_t *)(0xa54f42 + 0xe0);
        CALL_THIS(0x40e960, s, arg, &dummy);
        result = CALL_THIS(0x44a920, self, 1, s[0], s[1], s[2], s[3], 0);
        if (result != 0) return result;
        GAME_VAR(uint32_t, 0x5f3288) = CALL_CDECL(0x5bddb0, 2);
        GAME_VAR(uint32_t, 0x5f328c) = CALL_CDECL(0x5bddb0, 2);
        GAME_VAR(uint32_t, 0x5f3290) = CALL_CDECL(0x5c40b7, 0);
        FIELD(uint32_t, self, 0x88) = 0;
        FIELD(uint8_t, self, 0x8c) = 0;
        CALL_THIS(0x55d890, (uint32_t)(self + 0x14));
        CALL_THIS(0x477ea0, (uint32_t)(self + 4), FIELD(uint32_t, self, 8), FIELD(uint32_t, self, 0xc));
        return result;
    }
    }
    return result;
}
