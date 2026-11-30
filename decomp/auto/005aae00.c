#include "../decomp.h"

static void Notify_5aae00(uint32_t p, uint32_t code) {
    if (p == (GAME_VAR(uint32_t, 0xa54e5c) & 1)) {
        CALL_CDECL(0x45e240, code);
    }
}

/* checks whether a card can be activated by a player; returns 0xc00 if so, else 0 */
GAME_FN(0x5aae00, CDECLCALL, uint32_t, CanActivate_5aae00, (uint32_t p1, uint32_t p2)) {
    uint32_t id;
    uint32_t v;

    if ((uint16_t)p2 == 0) return 0;
    if (CALL_CDECL(0x402690, p2) == 0) return 0;
    if ((uint16_t)CALL_CDECL(0x4022e0, p2) != 0x17a &&
        CALL_CDECL(0x56b440, p2 & 0xffff, 0xffffffff) != 0) {
        Notify_5aae00(p1, 0x10);
        return 0;
    }
    if (CALL_CDECL(0x570a10, p1, p2 & 0xffff) == 0) {
        Notify_5aae00(p1, 0x17);
        return 0;
    }
    if (CALL_CDECL(0x570b40, p1) == 0) {
        Notify_5aae00(p1, 0x11);
        return 0;
    }
    id = CALL_CDECL(0x4022e0, p2) & 0xffff;

    if (id > 0x2fe) {
        if (id > 0x546) {
            if (id < 0x5ea) return 0;
            if (id > 0x5ef) {
                if (id != 0x5f0) return 0;
                if (CALL_CDECL(0x56a000, p1) == 0) return 0;
                return 0xc00;
            }
            if (CALL_CDECL(0x5ab640, p1, p2) == 0) return 0;
            return 0xc00;
        }
        if (id == 0x546) {
            int32_t a, b;
            if (CALL_CDECL(0x56a000, p1) == 0) return 0;
            a = (int32_t)CALL_CDECL(0x569d50, 1 - p1);
            b = (int32_t)CALL_CDECL(0x569d50, p1);
            if (b + 1 >= a) return 0;
            return 0xc00;
        }
        if (id == 0x34d) {
            if (CALL_CDECL(0x5ab3f0, p1) == 0) return 0;
            return 0xc00;
        }
        if (id != 0x4e9) return 0;
        if (CALL_CDECL(0x5ab580, p1) == 0) return 0;
        return 0xc00;
    }

    if (id != 0x2fe) {
        if (id == 0x175) {
            if (CALL_CDECL(0x5ab280, p1) == 0) return 0;
            return 0xc00;
        }
        if (id < 0x175) {
            if (id < 0x37) return 0;
            if (id > 0x38 && id != 0x42) return 0;
            if (CALL_CDECL(0x5ab1a0, p1, p2 & 0xffff) == 0) return 0;
            return 0xc00;
        }
        if (id == 0x17a) {
            if (CALL_CDECL(0x56a000, p1) == 0) return 0;
            if (CALL_CDECL(0x5699c0, 0x4db) == 0) return 0;
            return 0xc00;
        }
        if (id < 0x2d6) return 0;
        if (id > 0x2d8) return 0;
    }

    if (CALL_CDECL(0x569cb0, p1) == 0) return 0;
    v = CALL_CDECL(0x4026c0, p2) & 0xffff;

    if (v <= 4) {
        if (CALL_CDECL(0x56a000, p1) != 0) return 0xc00;
    } else if (v <= 6) {
        if ((int32_t)CALL_CDECL(0x56a290, p1, 0xffffffff) < 1) {
            Notify_5aae00(p1, 0);
            return 0;
        }
        if (CALL_CDECL(0x5aab30, p1, 1) != 0) return 0xc00;
    } else {
        if ((int32_t)CALL_CDECL(0x56a290, p1, 0xffffffff) < 2) {
            Notify_5aae00(p1, 0);
            return 0;
        }
        if (CALL_CDECL(0x5aab30, p1, 1) != 0) return 0xc00;
    }
    Notify_5aae00(p1, 0xb);
    return 0;
}
