#include "../decomp.h"

/* validates a card-related structure against its type code, id and a couple of bitfields */
GAME_FN(0x581790, CDECLCALL, uint32_t, sub_581790, (uint8_t *param_1, uint32_t param_2, int32_t param_3)) {
    uint32_t flags = *(uint32_t *)(param_1 + 0x10);
    (void)param_2;
    if (param_3 != 0) {
        return 0;
    }
    uint32_t w2 = *(uint16_t *)(param_1 + 0x2);
    if ((w2 & 0xfc0) != 0x700) {
        return 0;
    }
    uint32_t bit = w2 & 1;
    if (((flags >> 0x11) & 1) == bit) {
        return 0;
    }
    if (((flags >> 8) & 1) != bit) {
        return 0;
    }
    uint32_t uVar4 = CALL_CDECL(0x568b90, flags & 0xff);
    uint32_t idarg = (uVar4 & 0xffff0000u) | (uint32_t)*(uint16_t *)param_1;
    uint32_t id = CALL_CDECL(0x4022e0, idarg) & 0xffff;
    if (id == 0x46e) {
        if ((flags & 0x1e00) < 0xa00) {
            return 0;
        }
        if ((CALL_CDECL(0x4025d0, uVar4) & 0xffff) == 0x15) {
            return 0;
        }
    } else if (id == 0x46f) {
        if ((flags & 0x1e00) < 0xa00) {
            return 0;
        }
        if ((CALL_CDECL(0x4025d0, uVar4) & 0xffff) != 0x15) {
            return 0;
        }
    } else if (id == 0x47d) {
        if ((flags & 0x1e00) >= 0xa00) {
            return 0;
        }
        if (CALL_CDECL(0x402690, uVar4) == 0) {
            return 0;
        }
        if ((flags & 0x3c0000) != 0x2c0000) {
            return 0;
        }
        return 1;
    } else {
        return 0;
    }
    if (flags & 0x400000) {
        return 0;
    }
    if ((flags & 0x3c0000) != 0x380000) {
        return 0;
    }
    return 1;
}
