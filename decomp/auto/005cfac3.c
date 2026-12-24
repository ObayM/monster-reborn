#include "../decomp.h"

/* Parses "NAME=VALUE", records NAME in an internal string table, and mirrors it into the Win32 environment */
GAME_FN(0x5cfac3, CDECLCALL, uint32_t, Env_Set_5cfac3, (uint32_t param_1, uint32_t param_2)) {
    uint8_t *eqp;
    uint32_t bVar6;
    uint32_t eax;
    uint32_t esi;
    uint32_t *base;
    uint32_t *saved_base;
    int32_t idx;

    if (param_1 == 0) return 0xffffffff;
    eqp = (uint8_t *)CALL_CDECL(0x5cfd6a, param_1, 0x3d);
    if (eqp == 0) return 0xffffffff;
    if (param_1 == (uint32_t)eqp) return 0xffffffff;

    bVar6 = (eqp[1] == 0) ? 1u : 0u;

    eax = GAME_VAR(uint32_t, 0xa539b0);
    if (eax == GAME_VAR(uint32_t, 0xa539b4)) {
        eax = CALL_CDECL(0x5cfca2, eax);
        GAME_VAR(uint32_t, 0xa539b0) = eax;
    }

    if (eax == 0) {
        if (param_2 == 0 || GAME_VAR(uint32_t, 0xa539b8) == 0) {
            uint32_t p;
            if (bVar6 != 0) return 0;
            p = CALL_CDECL(0x5c5b32, 4);
            GAME_VAR(uint32_t, 0xa539b0) = p;
            if (p == 0) return 0xffffffff;
            *(uint32_t *)p = 0;
            if (GAME_VAR(uint32_t, 0xa539b8) == 0) {
                uint32_t p2 = CALL_CDECL(0x5c5b32, 4);
                GAME_VAR(uint32_t, 0xa539b8) = p2;
                if (p2 == 0) return 0xffffffff;
                *(uint32_t *)p2 = 0;
            }
        } else {
            if (CALL_CDECL(0x5cf3ec) != 0) return 0xffffffff;
        }
    }

    esi = (uint32_t)eqp - param_1;
    base = (uint32_t *)GAME_VAR(uint32_t, 0xa539b0);
    saved_base = base;
    idx = (int32_t)CALL_CDECL(0x5cfc4a, param_1, esi);

    if (idx < 0 || *base == 0) {
        uint32_t u;
        uint32_t size;
        uint32_t *nb;
        if (bVar6 != 0) return 0;
        u = (uint32_t)idx;
        if (idx < 0) u = 0u - u;
        size = u * 4 + 8;
        nb = (uint32_t *)CALL_CDECL(0x5c7124, (uint32_t)saved_base, size);
        if (nb == 0) return 0xffffffff;
        nb[u] = param_1;
        nb[u + 1] = 0;
        GAME_VAR(uint32_t, 0xa539b0) = (uint32_t)nb;
    } else if (bVar6 == 0) {
        base[idx] = param_1;
    } else {
        uint32_t *p;
        uint32_t u;
        uint32_t *nb;
        CALL_CDECL(0x5c50aa, base[idx]);
        p = base + idx;
        u = (uint32_t)idx;
        while (*p != 0) {
            *p = p[1];
            u++;
            p++;
        }
        nb = (uint32_t *)CALL_CDECL(0x5c7124, (uint32_t)saved_base, u * 4);
        if (nb != 0) {
            GAME_VAR(uint32_t, 0xa539b0) = (uint32_t)nb;
        }
    }

    if (param_2 != 0) {
        uint32_t len = CALL_CDECL(0x5c6070, param_1);
        uint32_t nameBuf = CALL_CDECL(0x5c5b32, len + 2);
        if (nameBuf != 0) {
            uint32_t atEq;
            uint32_t val;
            CALL_CDECL(0x5c91b0, nameBuf, param_1);
            atEq = nameBuf - param_1 + (uint32_t)eqp;
            *(uint8_t *)atEq = 0;
            val = (bVar6 != 0) ? 0u : (atEq + 1);
            CALL_STD(GAME_VAR(uint32_t, 0x5da208), nameBuf, val);
            CALL_CDECL(0x5c50aa, nameBuf);
        }
    }
    return 0;
}
