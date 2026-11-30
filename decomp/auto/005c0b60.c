#include "../decomp.h"

/* builds the sound-effect table: counts the name list at 0x5efd48 and allocates and fills the per-sound arrays; cleans up and returns 0 on failure */
GAME_FN(0x5c0b60, CDECLCALL, uint32_t, SoundTable_Init_5c0b60, (void)) {
    int32_t n = 0;
    int32_t i;
    uint32_t p;
    uint32_t *edi;
    uint32_t *obj;

    if (GAME_VAR(uint32_t, 0x5efd48) != 0) {
        uint32_t a = 0x5efd48;
        uint32_t c;
        do {
            c = *(uint32_t *)(a + 0x10);
            a += 0x10;
            n++;
        } while (c != 0);
    }
    GAME_VAR(int32_t, 0xa53880) = n;
    if (n == 0) {
        CALL_CDECL(0x5c0e00);
        return 0;
    }

    p = CALL_CDECL(0x54a1d0, 0x6c);
    if (p != 0) {
        p = CALL_THIS(0x55ff10, p);
    }
    GAME_VAR(uint32_t, 0xa53884) = p;
    if (p == 0) {
        CALL_CDECL(0x5c0e00);
        return 0;
    }

    p = CALL_CDECL(0x54a1d0, (uint32_t)(n * 8 + 8));
    GAME_VAR(uint32_t, 0xa53888) = p;
    edi = (uint32_t *)p;
    if (p == 0) {
        CALL_CDECL(0x5c0e00);
        return 0;
    }

    p = CALL_CDECL(0x54a1d0, (uint32_t)n << 8);
    GAME_VAR(uint32_t, 0xa53890) = p;
    if (p == 0) {
        CALL_CDECL(0x5c0e00);
        return 0;
    }

    i = 0;
    if (n > 0) {
        do {
            uint32_t buf = (uint32_t)i * 0x100 + GAME_VAR(uint32_t, 0xa53890);
            uint32_t pre = GAME_VAR(uint32_t, 0xa5389c);
            uint32_t nm = *(uint32_t *)(0x5efd48 + (uint32_t)i * 0x10);
            CALL_CDECL(GAME_VAR(uint32_t, 0x5da2b4), buf, 0x5f0a0c, pre, nm);
            edi[1] = 0x10;
            edi[0] = (uint32_t)i * 0x100 + GAME_VAR(uint32_t, 0xa53890);
            edi += 2;
            i++;
        } while (i < n);
    }
    edi[0] = 0;

    obj = (uint32_t *)GAME_VAR(uint32_t, 0xa53884);
    CALL_THIS(((uint32_t *)*obj)[1], obj, GAME_VAR(uint32_t, 0xa53888));

    p = CALL_CDECL(0x54a1d0, (uint32_t)(n * 0x18));
    GAME_VAR(uint32_t, 0xa5388c) = p;
    if (p == 0) {
        CALL_CDECL(0x5c0e00);
        return 0;
    }

    i = 0;
    if (n > 0) {
        do {
            uint32_t *e;
            void *loc;
            obj = (uint32_t *)GAME_VAR(uint32_t, 0xa53884);
            if (CALL_THIS(((uint32_t *)*obj)[2], obj, (uint32_t)i, 0xffffffffu) != 0) {
                CALL_CDECL(0x5c0e00);
                return 0;
            }
            e = (uint32_t *)(GAME_VAR(uint32_t, 0xa5388c) + (uint32_t)i * 0x18);
            e[0] = 0x57331001;
            e[1] = CALL_THIS(0x560190, GAME_VAR(uint32_t, 0xa53884), (uint32_t)i);
            loc = e;
            e[2] = *(uint32_t *)(0x5efd50 + (uint32_t)i * 0x10);
            CALL_CDECL(0x5c0ee0, &loc);
            i++;
        } while (i < n);
    }

    p = CALL_CDECL(0x54a1d0, (uint32_t)n * 4);
    GAME_VAR(uint32_t, 0xa53894) = p;
    if (p == 0) {
        CALL_CDECL(0x5c0e00);
        return 0;
    }

    i = 0;
    if (n > 0) {
        do {
            uint32_t r = CALL_CDECL(0x5c0f80, &i);
            if ((r & 0xff) == 0) {
                CALL_CDECL(0x5c0e00);
                return 0;
            }
            i++;
        } while (i < n);
    }
    return 1;
}
