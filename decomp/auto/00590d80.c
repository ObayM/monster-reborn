#include "../decomp.h"

/* validates a script/entity entry selected by param, posts events and updates state */
GAME_FN(0x590d80, CDECLCALL, uint32_t, sub_590d80_590d80, (uint8_t *param)) {
    uint32_t w = *(uint16_t *)(param + 2);
    uint32_t sel = w & 1;
    uint32_t idx = (w >> 1) & 0x1f;

    uint32_t res = CALL_CDECL(0x56a400, sel);

    uint8_t *entry = (uint8_t *)0xa55d74 + sel * 0xd44 + idx * 0x90;
    uint32_t kind = ((uint32_t)(*(uint8_t *)(entry + 6)) >> 2) & 0xf;

    if ((*(uint8_t *)(param + 4) & 4) != 0) {
        return 0;
    }
    if ((*(uint32_t *)entry & 0xfff) != (uint32_t)(*(uint16_t *)(param + 0))) {
        return 0;
    }

    if ((w & 0x3000) == 0) {
        uint32_t r = CALL_CDECL(0x5b9170, (w << 15) | 0xe5u, 0, idx, 0);
        return r & 0xffff0000u;
    }

    if (kind > 3) {
        return 0;
    }

    uint32_t sVar3 = 0x605 + kind;
    uint32_t flag = sel ? 0x8000u : 0u;

    uint32_t r = CALL_CDECL(0x569300, sel, sVar3);
    if (r != 0) {
        CALL_CDECL(0x5b9170, flag | 0x8bu, idx, 1, 0);
        CALL_CDECL(0x5791d0, sel, sVar3, res);
        CALL_CDECL(0x5b9170, flag | 0xe5u, kind + 1, res, 0);
        uint32_t rr = CALL_CDECL(0x5b9170, flag | 0x60u, 0, 0, 0);
        return rr & 0xffff0000u;
    }

    uint32_t uVar6 = 0;
    uint8_t count = *(uint8_t *)(0xa55d68 + sel * 0xd44);
    if (count != 0) {
        uint8_t *p = (uint8_t *)0xa56434 + sel * 0xd44;
        uint32_t i = 0;
        for (;;) {
            uint32_t low = (uint32_t)(*(uint16_t *)p) & 0xfff;
            uint32_t rr = CALL_CDECL(0x4022e0, low);
            uVar6 = rr;
            if ((rr & 0xffffu) == sVar3) {
                break;
            }
            i++;
            p += 4;
            if ((uint32_t)count <= i) {
                return rr & 0xffff0000u;
            }
        }

        CALL_CDECL(0x5b9170, flag | 0x8bu, idx, 1, 0);

        uint32_t v = *(uint32_t *)((uint8_t *)0xa56434 + sel * 0xd44 + i * 4);
        uint32_t q = ((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2;
        CALL_CDECL(0x576110, sel, 0xb, q, sel, res, 1, 0);

        CALL_CDECL(0x5b9170, flag | 0xe5u, kind + 1, res, 0);

        uint32_t v2 = *(uint32_t *)((uint8_t *)0xa56434 + sel * 0xd44 + i * 4);
        uint32_t q2 = ((v2 >> 12) & 1) + ((v2 >> 24) & 0x7f) * 2;
        uint32_t j = CALL_CDECL(0x570c70, sel, q2);
        uVar6 = 0;
        if (j != 0) {
            uint32_t c = CALL_CDECL(0x402460, 0x443);
            CALL_CDECL(0x578400, sel, c);
            uVar6 = CALL_CDECL(0x5784e0, sel, 2000);
        }
    }
    return uVar6 & 0xffff0000u;
}
