#include "../decomp.h"

/* MSVC exception handler: locates the active handler record and dispatches the filter or handler. */
GAME_FN(0x5cc618, CDECLCALL, int32_t, ExceptHandler_5cc618, (uint32_t param_1, uint32_t param_2)) {
    uint32_t *ptd = (uint32_t *)CALL(getptd_5c6db3);
    uint32_t *ctx = (uint32_t *)CALL(FindEntry_5cc756, param_1,
                                           FIELD(uint32_t, ptd, 0x50));

    if (ctx == NULL) {
        return (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da0cc), param_2);
    }

    uint32_t handler = ctx[2];
    if (handler == 0) {
        return (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da0cc), param_2);
    }

    if (handler == 5) {
        ctx[2] = 0;
        return 1;
    }

    if (handler == 1) {
        return -1;
    }

    uint32_t saved54 = FIELD(uint32_t, ptd, 0x54);
    FIELD(uint32_t, ptd, 0x54) = param_2;

    uint32_t scope = ctx[1];
    if (scope == 8) {
        uint32_t start = GAME_VAR(uint32_t, 0x5f1f40);
        uint32_t end = GAME_VAR(uint32_t, 0x5f1f44) + start;

        if ((int32_t)start < (int32_t)end) {
            uint32_t off = (start + start * 2u) << 2;
            do {
                uint32_t base = FIELD(uint32_t, ptd, 0x50);
                off += 0x0cu;
                *(uint32_t *)(base + off - 4u) = 0;

                uint32_t g40 = GAME_VAR(uint32_t, 0x5f1f40);
                uint32_t g44 = GAME_VAR(uint32_t, 0x5f1f44);
                start = start + 1u;
                end = g40 + g44;
            } while ((int32_t)start < (int32_t)end);
        }

        uint32_t code = ctx[0];
        uint32_t old58 = FIELD(uint32_t, ptd, 0x58);

        if (code == 0xc000008eu) {
            FIELD(uint32_t, ptd, 0x58) = 0x83u;
        } else if (code == 0xc0000090u) {
            FIELD(uint32_t, ptd, 0x58) = 0x81u;
        } else if (code == 0xc0000091u) {
            FIELD(uint32_t, ptd, 0x58) = 0x84u;
        } else if (code == 0xc0000093u) {
            FIELD(uint32_t, ptd, 0x58) = 0x85u;
        } else if (code == 0xc000008du) {
            FIELD(uint32_t, ptd, 0x58) = 0x82u;
        } else if (code == 0xc000008fu) {
            FIELD(uint32_t, ptd, 0x58) = 0x86u;
        } else if (code == 0xc0000092u) {
            FIELD(uint32_t, ptd, 0x58) = 0x8au;
        }

        CALL_CDECL(handler, 8u, FIELD(uint32_t, ptd, 0x58));
        FIELD(uint32_t, ptd, 0x58) = old58;
    } else {
        ctx[2] = 0;
        CALL_CDECL(handler, scope);
    }

    FIELD(uint32_t, ptd, 0x54) = saved54;
    return -1;
}
