#include "../decomp.h"

static uint32_t Str_Length_418560(const char *s) {
    uint32_t n = 0;
    while (s[n] != '\0') n++;
    return n;
}

static void CopyBytes_418560(uint8_t *dst, const uint8_t *src, uint32_t n) {
    volatile uint8_t *d = dst;
    while (n != 0) {
        *d = *src;
        d++;
        src++;
        n--;
    }
}

/* singleton initializer: creates both card-list objects and loads their list files */
GAME_FN(0x418560, THISCALL, uint8_t *, CardList_EnsureInit, (uint8_t *self)) {
    uint32_t old_count;
    uint8_t *objA;
    uint8_t *objB;
    uint8_t alloc8;
    uint32_t sbuf[4];
    uint32_t len;
    uint32_t ok;
    uint32_t vtbl;
    uint32_t fn;
    uint32_t subptr;
    uint32_t tmp;
    uint32_t idx1;
    uint32_t idx2;
    uint8_t *dst;

    FIELD(uint32_t, self, 0) = 0x5da888;
    old_count = GAME_VAR(uint32_t, 0x5f2ff0);
    GAME_VAR(uint32_t, 0x5f2ff0) = old_count + 1;

    if (old_count == 0) {
        objA = (uint8_t *)CALL(new_54a1d0, 0x8c);
        if (objA != 0) {
            CALL(sub_417f80, objA);
            CALL(sub_44c710, objA + 0x5c);
            FIELD(uint32_t, objA, 0) = 0x5da4b0;
            FIELD(uint8_t, objA, 0x6c) = 0;
            FIELD(uint32_t, objA, 0x78) = 0;
            FIELD(uint32_t, objA, 0x74) = 0;
            FIELD(uint32_t, objA, 0x70) = 0;
            alloc8 = (uint8_t)ORIG_STACK(uint8_t, 0x13);
            FIELD(uint8_t, objA, 0x7c) = alloc8;
            CALL(RefString_Release, objA + 0x7c, 0);
            FIELD(uint32_t, objA, 0) = 0x5da45c;
        } else {
            objA = 0;
        }
        GAME_VAR(uint32_t, 0x5f2ff8) = (uint32_t)objA;

        objB = (uint8_t *)CALL(new_54a1d0, 0x8c);
        if (objB != 0) {
            CALL(sub_417f80, objB);
            CALL(sub_44c710, objB + 0x5c);
            FIELD(uint32_t, objB, 0) = 0x5da4b0;
            FIELD(uint8_t, objB, 0x6c) = 0;
            FIELD(uint32_t, objB, 0x78) = 0;
            FIELD(uint32_t, objB, 0x74) = 0;
            FIELD(uint32_t, objB, 0x70) = 0;
            alloc8 = (uint8_t)ORIG_STACK(uint8_t, 0x13);
            CALL(sub_486050, objB + 0x7c, (uint32_t)&alloc8);
            FIELD(uint32_t, objB, 0) = 0x5da45c;
        } else {
            objB = 0;
        }

        alloc8 = (uint8_t)ORIG_STACK(uint8_t, 0x13);
        GAME_VAR(uint32_t, 0x5f2ff4) = (uint32_t)objB;

        sbuf[0] = 0;
        sbuf[1] = 0;
        sbuf[2] = 0;
        sbuf[3] = 0;
        ((uint8_t *)sbuf)[0] = alloc8;
        CALL(RefString_Release, (uint8_t *)sbuf, 0);

        len = Str_Length_418560((const char *)STR(0x5eb89c, "Mege/card/list_card.txt"));
        ok = CALL(StrBuf_Reserve, (uint8_t *)sbuf, len, 1);
        if ((uint8_t)ok != 0) {
            dst = (uint8_t *)sbuf[1];
            CopyBytes_418560(dst, (const uint8_t *)STR(0x5eb89c, "Mege/card/list_card.txt"), len);
            dst[len] = 0;
            sbuf[2] = len;
        }

        objA = (uint8_t *)GAME_VAR(uint32_t, 0x5f2ff8);
        vtbl = FIELD(uint32_t, objA, 0);
        fn = FIELD(uint32_t, (void *)vtbl, 0);
        CALL_THIS(fn, objA, sbuf[0], sbuf[1], sbuf[2], sbuf[3]);

        alloc8 = (uint8_t)ORIG_STACK(uint8_t, 0x13);
        ((uint8_t *)sbuf)[0] = alloc8;
        CALL(RefString_Release, (uint8_t *)sbuf, 0);

        len = Str_Length_418560((const char *)STR(0x5eb884, "Mege/mini/list_card.txt"));
        ok = CALL(StrBuf_Reserve, (uint8_t *)sbuf, len, 1);
        if ((uint8_t)ok != 0) {
            dst = (uint8_t *)sbuf[1];
            CopyBytes_418560(dst, (const uint8_t *)STR(0x5eb884, "Mege/mini/list_card.txt"), len);
            dst[len] = 0;
            sbuf[2] = len;
        }

        objB = (uint8_t *)GAME_VAR(uint32_t, 0x5f2ff4);
        vtbl = FIELD(uint32_t, objB, 0);
        fn = FIELD(uint32_t, (void *)vtbl, 0);
        CALL_THIS(fn, objB, sbuf[0], sbuf[1], sbuf[2], sbuf[3]);

        objA = (uint8_t *)GAME_VAR(uint32_t, 0x5f2ff8);
        idx1 = 0;
        subptr = FIELD(uint32_t, objA, 0x50);
        vtbl = FIELD(uint32_t, (void *)subptr, 0);
        fn = FIELD(uint32_t, (void *)vtbl, 0);
        CALL_THIS(fn, (void *)subptr, (uint32_t)&idx1);

        vtbl = FIELD(uint32_t, objA, 0);
        fn = FIELD(uint32_t, (void *)vtbl, 8);
        CALL_THIS(fn, objA, idx1, 0xffffffff);

        tmp = FIELD(uint32_t, objA, 0x28);
        FIELD(uint32_t, (void *)tmp, idx1 * 4) = 0;

        tmp = FIELD(uint32_t, objA, 0x60);
        subptr = FIELD(uint32_t, (void *)tmp, idx1 * 8 + 4);
        vtbl = FIELD(uint32_t, (void *)subptr, 0);
        fn = FIELD(uint32_t, (void *)vtbl, 0x38);
        CALL_THIS(fn, (void *)subptr, 0x5f2ffc, 0x5f3000);

        objB = (uint8_t *)GAME_VAR(uint32_t, 0x5f2ff4);
        idx2 = 0;
        subptr = FIELD(uint32_t, objB, 0x50);
        vtbl = FIELD(uint32_t, (void *)subptr, 0);
        fn = FIELD(uint32_t, (void *)vtbl, 0);
        CALL_THIS(fn, (void *)subptr, (uint32_t)&idx2);

        vtbl = FIELD(uint32_t, objB, 0);
        fn = FIELD(uint32_t, (void *)vtbl, 8);
        CALL_THIS(fn, objB, idx2, 0xffffffff);

        tmp = FIELD(uint32_t, objB, 0x28);
        FIELD(uint32_t, (void *)tmp, idx2 * 4) = 0;

        tmp = FIELD(uint32_t, objB, 0x60);
        subptr = FIELD(uint32_t, (void *)tmp, idx2 * 8 + 4);
        vtbl = FIELD(uint32_t, (void *)subptr, 0);
        fn = FIELD(uint32_t, (void *)vtbl, 0x38);
        CALL_THIS(fn, (void *)subptr, 0x5f3004, 0x5f3008);
    }

    return self;
}
