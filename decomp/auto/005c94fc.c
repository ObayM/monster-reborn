#include "../decomp.h"

/* queries a device ID/string through a callback and compares it against configured values, updating status flags */
GAME_FN(0x5c94fc, STDCALL, uint32_t, CheckDevice_5c94fc, (uint32_t arg)) {
    uint8_t buf[0x78];
    uint32_t id;
    uint32_t code;
    uint32_t r;
    uint32_t limit;

    id = CALL(HexStrToInt_5c9aed, arg);

    code = (((0u - (uint32_t)(GAME_VAR(uint32_t, 0xa53a3c) != 0)) & 0xfffff005u) + 0x1002u);
    r = CALL_STD(GAME_VAR(uint32_t, 0xa53a58), id, code, (uint32_t)buf, 0x78u);
    if (r == 0) {
        GAME_VAR(uint32_t, 0xa53a50) = 0;
        return 1;
    }

    if (CALL(StrICmp_5cdb20, GAME_VAR(uint32_t, 0xa53a4c), (uint32_t)buf) == 0) {
        code = (((0u - (uint32_t)(GAME_VAR(uint32_t, 0xa53a44) != 0)) & 0xfffff002u) + 0x1001u);
        r = CALL_STD(GAME_VAR(uint32_t, 0xa53a58), id, code, (uint32_t)buf, 0x78u);
        if (r == 0) {
            GAME_VAR(uint32_t, 0xa53a50) = 0;
            return 1;
        }
        if (CALL(StrICmp_5cdb20, GAME_VAR(uint32_t, 0xa53a48), (uint32_t)buf) == 0) {
            GAME_VAR(uint32_t, 0xa53a50) |= 0x304u;
            GAME_VAR(uint32_t, 0xa53a54) = id;
            GAME_VAR(uint32_t, 0xa53a38) = id;
        } else if ((GAME_VAR(uint32_t, 0xa53a50) & 2u) == 0) {
            limit = GAME_VAR(uint32_t, 0xa53a40);
            if (limit == 0 ||
                CALL(strnicmp_5cdbf0, GAME_VAR(uint32_t, 0xa53a48), (uint32_t)buf, limit) != 0) {
                if ((GAME_VAR(uint32_t, 0xa53a50) & 1u) == 0) {
                    if (CALL(Table_ContainsWord, id) != 0) {
                        GAME_VAR(uint32_t, 0xa53a50) |= 1u;
                        GAME_VAR(uint32_t, 0xa53a54) = id;
                    }
                }
            } else {
                GAME_VAR(uint32_t, 0xa53a50) |= 2u;
                GAME_VAR(uint32_t, 0xa53a54) = id;
                if (CALL(strlen_5c6070, GAME_VAR(uint32_t, 0xa53a48)) == GAME_VAR(uint32_t, 0xa53a40))
                    GAME_VAR(uint32_t, 0xa53a38) = id;
            }
        }
    }

    if ((GAME_VAR(uint32_t, 0xa53a50) & 0x300u) == 0x300u)
        goto done;

    code = (((0u - (uint32_t)(GAME_VAR(uint32_t, 0xa53a44) != 0)) & 0xfffff002u) + 0x1001u);
    r = CALL_STD(GAME_VAR(uint32_t, 0xa53a58), id, code, (uint32_t)buf, 0x78u);
    if (r == 0) {
        GAME_VAR(uint32_t, 0xa53a50) = 0;
        return 1;
    }

    if (CALL(StrICmp_5cdb20, GAME_VAR(uint32_t, 0xa53a48), (uint32_t)buf) == 0) {
        GAME_VAR(uint32_t, 0xa53a50) |= 0x200u;
        if (GAME_VAR(uint32_t, 0xa53a44) != 0) goto set100;
        if (GAME_VAR(uint32_t, 0xa53a40) == 0) goto set100;
        if (CALL(strlen_5c6070, GAME_VAR(uint32_t, 0xa53a48)) != GAME_VAR(uint32_t, 0xa53a40)) goto set100;
        if (CALL(sub_5c996f, id, 1) == 0) goto done;
    } else {
        if (GAME_VAR(uint32_t, 0xa53a44) != 0) goto done;
        if (GAME_VAR(uint32_t, 0xa53a40) == 0) goto done;
        if (CALL(strnicmp_5cdbf0, GAME_VAR(uint32_t, 0xa53a48), (uint32_t)buf, GAME_VAR(uint32_t, 0xa53a40)) != 0) goto done;
        if (CALL(sub_5c996f, id, 0) == 0) goto done;
    }

set100:
    GAME_VAR(uint32_t, 0xa53a50) |= 0x100u;
    if (GAME_VAR(uint32_t, 0xa53a38) == 0)
        GAME_VAR(uint32_t, 0xa53a38) = id;

done:
    return ((~GAME_VAR(uint32_t, 0xa53a50)) >> 2) & 1u;
}
