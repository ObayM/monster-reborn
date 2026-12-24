#include "../decomp.h"

GAME_FN(0x58FA90, CDECLCALL, uint32_t, sub_58fa90, (uint16_t *param_1, uint32_t param_2)) {
    uint8_t *pb = (uint8_t *)param_1;
    uint16_t state;

    if ((pb[4] & 4) != 0) {
        return 0;
    }

    state = (uint16_t)(GAME_VAR(uint16_t, 0xA55C8A) & 0xFF);

    switch (state) {
    case 0x76: {
        uint32_t idx, v, r;
        uint16_t *p;

        idx = (uint32_t)(GAME_VAR(uint16_t, 0xA55C8A) >> 8);
        v = (uint32_t)param_1[idx + 3];
        p = (uint16_t *)CALL_CDECL(0x5700F0, (uint32_t)(pb[2] & 1), 0xB, v);
        r = CALL_CDECL(0x402690, (uint32_t)(*p & 0xFFF));
        if ((int32_t)r != 0) {
            CALL_CDECL(0x5ADB10, (uint32_t)(pb[2] & 1), (uint32_t)p, 1, 0, 0xB, v);
            return 0;
        }
        CALL_CDECL(0x575AF0, (uint32_t)(pb[2] & 1), (uint32_t)p, 0);
        break;
    }

    case 0x77: {
        uint32_t i, v, u, idx;
        uint16_t *pu;
        uint16_t cur, puval;

        i = 0;
        pu = param_1 + 3;
        do {
            if (i != (uint32_t)(GAME_VAR(uint16_t, 0xA55C8A) >> 8)) {
                v = (uint32_t)*pu;
                u = CALL_CDECL(0x5700F0, (uint32_t)(pb[2] & 1), 0xB, v);
                CALL_CDECL(0x575AF0, (uint32_t)(pb[2] & 1), u, 0);

                idx = (uint32_t)(GAME_VAR(uint16_t, 0xA55C8A) >> 8);
                cur = param_1[idx + 3];
                puval = *pu;
                param_1[idx + 3] = (uint16_t)(cur - (uint16_t)(puval < cur ? 1 : 0));
            }
            i++;
            pu++;
        } while ((int32_t)i < 3);
        return 0x76;
    }

    case 0x78: {
        uint32_t idx, u;
        uint8_t *buf;

        idx = (uint32_t)(GAME_VAR(uint16_t, 0xA55C8A) >> 8);
        u = CALL_CDECL(0x570230, (uint32_t)(pb[2] & 1), 0xB, (uint32_t)param_1[idx + 3]);
        u = CALL_CDECL(0x402290, u);
        buf = (uint8_t *)guest_frame() + 0xC;
        CALL_CDECL(0x5BDF40, (uint32_t)buf, 0x108, u);
        CALL_CDECL(0x5BF800, (uint32_t)buf);
        return 0x77;
    }

    case 0x79: {
        int32_t i;
        uint16_t *pu;
        uint16_t hi;

        i = 0;
        pu = param_1 + 3;
        hi = 0;
        do {
            uint32_t r;
            r = CALL_CDECL(0x570230, (uint32_t)(pb[2] & 1), 0xB, (uint32_t)*pu);
            if ((uint16_t)r == GAME_VAR(uint16_t, 0xA57822)) {
                uint16_t oldw;
                oldw = GAME_VAR(uint16_t, 0xA55C8A);
                GAME_VAR(uint16_t, 0xA55C8A) =
                    (uint16_t)(((uint16_t)(uint8_t)i << 8) | (oldw & 0xFF));
                hi = 0;
                break;
            }
            i++;
            pu++;
            hi = (uint16_t)(r >> 16);
        } while (i < 3);

        {
            uint32_t idx, concat, arg1, b;
            idx = (uint32_t)(GAME_VAR(uint16_t, 0xA55C8A) >> 8);
            concat = ((uint32_t)hi << 16) | (uint32_t)param_1[1];
            arg1 = (concat << 15) | 8;
            b = (uint32_t)pb[2 * (idx + 3)];
            CALL_CDECL(0x5B9170, arg1, (uint32_t)(pb[2] & 1), (b << 8) | 0xB, 0);
        }
        return 0x78;
    }

    case 0x7A: {
        int32_t i;
        uint16_t *pu;

        i = 2;
        pu = param_1 + 5;
        do {
            int32_t j;
            uint16_t tmp;
            j = (int32_t)CALL_CDECL(0x5BDDB0, (uint32_t)(i + 1));
            tmp = param_1[j + 3];
            param_1[j + 3] = *pu;
            *pu = tmp;
            i -= 1;
            pu -= 1;
        } while (i > 0);

        CALL_CDECL(0x5BCFE0, 1 - (uint32_t)(pb[2] & 1),
                   (uint32_t)param_1[0], (uint32_t)(param_1 + 3), 3);
        return 0x79;
    }

    case 0x7B: {
        uint32_t idxval, a, r;
        uint16_t *item;

        if (CALL_CDECL(0x5AA440, 1) == 0) {
            return 0x7B;
        }

        idxval = GAME_VAR(uint32_t, 0xA5504C);
        a = (uint32_t)(pb[2] & 1);
        item = (uint16_t *)(0xA56434u + 2u * (idxval + a * 0x351u));
        r = CALL_CDECL(0x402690, (uint32_t)(*item & 0xFFF));
        if (r != 0) {
            return 0x7B;
        }

        if (GAME_VAR(uint32_t, 0xA5504C) == (uint32_t)param_1[4]) {
            return 0x7B;
        }

        r = CALL_CDECL(0x5AA480);
        if (r == 0) {
            return 0x7B;
        }

        {
            uint32_t concat, arg1;
            concat = ((uint32_t)(uint16_t)(r >> 16) << 16) | (uint32_t)param_1[1];
            arg1 = (concat << 15) | 8;
            idxval = GAME_VAR(uint32_t, 0xA5504C);
            CALL_CDECL(0x5B9170, arg1, (uint32_t)(pb[2] & 1),
                       ((idxval & 0xFF) << 8) | 0xB, 0);
        }
        param_1[5] = (uint16_t)GAME_VAR(uint32_t, 0xA5504C);
        return 0x7A;
    }

    case 0x7D: {
        uint32_t idxval, a, r;
        uint16_t *item;

        if ((GAME_VAR(uint32_t, 0xA54E54) & 0x102) != 0) {
            return 0x7E;
        }
        if (CALL_CDECL(0x5AA440, 1) == 0) {
            return 0x7D;
        }

        idxval = GAME_VAR(uint32_t, 0xA5504C);
        a = (uint32_t)(pb[2] & 1);
        item = (uint16_t *)(0xA56434u + 2u * (idxval + a * 0x351u));
        r = CALL_CDECL(0x402690, (uint32_t)(*item & 0xFFF));
        if (r != 0) {
            return 0x7D;
        }

        r = CALL_CDECL(0x5AA480);
        if (r != 0) {
            uint32_t concat, arg1;
            concat = ((uint32_t)(uint16_t)(r >> 16) << 16) | (uint32_t)param_1[1];
            arg1 = (concat << 15) | 8;
            idxval = GAME_VAR(uint32_t, 0xA5504C);
            CALL_CDECL(0x5B9170, arg1, (uint32_t)(pb[2] & 1),
                       ((idxval & 0xFF) << 8) | 0xB, 0);
            param_1[4] = (uint16_t)GAME_VAR(uint32_t, 0xA5504C);
            return 0x7B;
        }
        return 0x7D;
    }

    case 0x7E: {
        uint8_t *buf;
        buf = (uint8_t *)guest_frame() + 0xC;
        CALL_CDECL(0x5BDFC0, (uint32_t)buf, 0x4B, 2);
        CALL_CDECL(0x5BF800, (uint32_t)buf);
        return 0x7D;
    }

    case 0x7F: {
        uint32_t idxval, a, r;
        uint16_t uv;
        uint16_t *item;

        if ((GAME_VAR(uint32_t, 0xA54E54) & 0x102) != 0) {
            return 0x80;
        }

        r = CALL_CDECL(0x5AA440, 1);
        if (r != 0) {
            idxval = GAME_VAR(uint32_t, 0xA5504C);
            a = (uint32_t)(pb[2] & 1);
            item = (uint16_t *)(0xA56434u + 2u * (idxval + a * 0x351u));
            uv = *item;

            r = CALL_CDECL(0x402690, (uint32_t)(uv & 0xFFF));
            if (r != 0) {
                r = CALL_CDECL(0x570B70, (uint32_t)(pb[2] & 1),
                               (uint32_t)(uv & 0xFFF));
                if (r != 0) {
                    r = CALL_CDECL(0x5AA480);
                    if (r != 0) {
                        uint32_t concat, arg1;
                        concat = ((uint32_t)(uint16_t)(r >> 16) << 16) |
                                 (uint32_t)param_1[1];
                        arg1 = (concat << 15) | 8;
                        idxval = GAME_VAR(uint32_t, 0xA5504C);
                        CALL_CDECL(0x5B9170, arg1, (uint32_t)(pb[2] & 1),
                                   ((idxval & 0xFF) << 8) | 0xB, 0);
                        param_1[3] = (uint16_t)GAME_VAR(uint32_t, 0xA5504C);
                        return 0x7E;
                    }
                }
            }
        }
        return 0x7F;
    }

    case 0x80: {
        uint32_t r;
        r = CALL_CDECL(0x5829D0, (uint32_t)param_1, param_2, 0);
        if (r != 0) {
            CALL_CDECL(0x5BF800, 0x49);
            return 0x7F;
        }
        break;
    }
    }

    return 0;
}
