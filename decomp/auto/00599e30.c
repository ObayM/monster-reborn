#include "../decomp.h"

/* builds the list of candidate cards/entries for a given selection code and side */
static uint32_t side_off(uint32_t side) {
    return (side & 1u) * 0xd44u;
}

static uint32_t get_list_count(uint32_t cnt_base, uint32_t side) {
    return *(uint8_t *)(cnt_base + side_off(side));
}

static uint32_t get_list_entry(uint32_t tbl_base, uint32_t side, uint32_t idx) {
    return *(uint32_t *)(tbl_base + side_off(side) + idx * 4u);
}

static void push_entry(uint32_t val, uint16_t type) {
    uint32_t cnt = GAME_VAR(uint16_t, 0xa585a4);
    ((uint32_t *)0xa582a4)[cnt] = val;
    ((uint16_t *)0xa584a4)[cnt] = type;
    if (cnt < 0x7fu) cnt++;
    GAME_VAR(uint16_t, 0xa585a4) = (uint16_t)cnt;
}

GAME_FN(0x599e30, CDECLCALL, uint32_t, Selection_Build_599e30,
        (uint32_t param1, uint32_t param2, uint32_t param3)) {
    uint32_t sel = param2 & 0xffffu;
    int flag1 = 0;
    int flag2 = 0;
    uint32_t local_8[2];

    GAME_VAR(uint16_t, 0xa585a4) = 0;

    if (sel == 0xffffu) {
        uint32_t side = param1 & 1u;
        uint32_t type;
        uint32_t src_base;
        uint32_t src_count;

        switch (param3) {
        case 0x0c:
            type = 8;
            src_count = get_list_count(0xa55d6b, side);
            src_base = 0xa566b4;
            break;
        case 0x0d:
            type = 2;
            src_count = get_list_count(0xa55d69, side);
            src_base = 0xa56574;
            break;
        case 0x0e:
            type = 4;
            src_count = get_list_count(0xa55d6a, side);
            src_base = 0xa566f0;
            break;
        case 0x0f:
            type = 0x10;
            src_count = get_list_count(0xa55d6c, side);
            src_base = 0xa5686c;
            break;
        default:
            return 0;
        }

        GAME_VAR(uint16_t, 0xa585a4) = (uint16_t)src_count;
        /* the callees can change the count, so it is re-read everywhere */
        for (uint32_t i = 0; i < GAME_VAR(uint16_t, 0xa585a4); i++) {
            uint32_t dst = (uint32_t)(uintptr_t)((uint32_t *)0xa582a4 + i);
            uint32_t src = (uint32_t)(uintptr_t)((uint32_t *)(src_base + side_off(side)) + i);
            CALL_CDECL(0x5675c0, dst, src);
            ((uint16_t *)0xa584a4)[i] = (uint16_t)type;
        }
        return GAME_VAR(uint16_t, 0xa585a4);
    }

    switch (sel) {
    case 0x000f: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d68, s); i++) {
            uint32_t e = get_list_entry(0xa56434, s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL_CDECL(0x4022e0, id) == 0x4b2u)
                push_entry(get_list_entry(0xa56434, s, i), 1);
        }
        for (uint32_t i = 0; i < get_list_count(0xa55d69, s); i++) {
            uint32_t e = get_list_entry(0xa56574, s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL_CDECL(0x4022e0, id) == 0x4b2u)
                push_entry(get_list_entry(0xa56574, s, i), 2);
        }
        break;
    }
    case 0x002f: {
        flag1 = 1;
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d69, s); i++) {
            uint32_t e = get_list_entry(0xa56574, s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL_CDECL(0x4025d0, id) < 0x15u &&
                (uint16_t)CALL_CDECL(0x4027b0, id) <= 0x5dcu)
                push_entry(get_list_entry(0xa56574, s, i), 2);
        }
        break;
    }
    case 0x0065: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++) {
            uint32_t e = get_list_entry(0xa566f0, s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL_CDECL(0x4025d0, id) == 0x15u)
                push_entry(get_list_entry(0xa566f0, s, i), 4);
        }
        break;
    }
    case 0x00aa: {
        flag1 = 1;
        flag2 = 1;
        uint32_t s = param1 & 1u;
        uint32_t cnt = get_list_count(0xa55d69, s);
        uint32_t lim = cnt < 5u ? cnt : 5u;
        for (uint32_t i = 0; i < lim; i++)
            push_entry(get_list_entry(0xa56574, s, i), 2);
        break;
    }
    case 0x013d: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d68, s); i++) {
            uint32_t e = get_list_entry(0xa56434, s, i);
            uint32_t r = (uint16_t)CALL_CDECL(0x4022e0, e & 0xfffu);
            if (r > 0x3cu && (r < 0x3fu || r == 0x4e1u))
                push_entry(get_list_entry(0xa56434, s, i), 1);
        }
        for (uint32_t i = 0; i < get_list_count(0xa55d69, s); i++) {
            uint32_t e = get_list_entry(0xa56574, s, i);
            uint32_t r = (uint16_t)CALL_CDECL(0x4022e0, e & 0xfffu);
            if (r > 0x3cu && (r < 0x3fu || r == 0x4e1u))
                push_entry(get_list_entry(0xa56574, s, i), 2);
        }
        break;
    }
    case 0x0191: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++) {
            uint32_t e = get_list_entry(0xa566f0, s, i);
            uint32_t r = (uint16_t)CALL_CDECL(0x4022e0, e & 0xfffu);
            if (r == 0x3ebu || r == 0x40au)
                push_entry(get_list_entry(0xa566f0, s, i), 4);
        }
        break;
    }
    case 0x01a3:
    case 0x01f9:
    case 0x05e8: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6b, s); i++)
            push_entry(get_list_entry(0xa566b4, s, i), 8);
        break;
    }
    case 0x01a8: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d69, s); i++) {
            uint32_t e = get_list_entry(0xa56574, s, i);
            if ((uint16_t)CALL_CDECL(0x4022e0, e & 0xfffu) == 0x1a8u)
                push_entry(get_list_entry(0xa56574, s, i), 2);
        }
        break;
    }
    case 0x01ab: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++) {
            uint32_t e = get_list_entry(0xa566f0, s, i);
            if ((uint16_t)CALL_CDECL(0x4025d0, e & 0xfffu) == 0x16u)
                push_entry(get_list_entry(0xa566f0, s, i), 4);
        }
        break;
    }
    case 0x023d: {
        flag1 = 1;
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d69, s); i++) {
            uint32_t e = get_list_entry(0xa56574, s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL_CDECL(0x4025d0, id) < 0x15u &&
                (uint16_t)CALL_CDECL(0x402800, id) <= 0x5dcu)
                push_entry(get_list_entry(0xa56574, s, i), 2);
        }
        break;
    }
    case 0x03b1: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d69, s); i++) {
            uint32_t e = get_list_entry(0xa56574, s, i);
            uint32_t id = e & 0xfffu;
            if (CALL_CDECL(0x402690, id) == 0) {
                uint32_t r = (uint16_t)CALL_CDECL(0x4022e0, id);
                if (r < 0x605u || r > 0x608u)
                    push_entry(get_list_entry(0xa56574, s, i), 2);
            }
        }
        break;
    }
    case 0x03eb:
    case 0x040a:
    case 0x060b: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6b, s); i++) {
            uint32_t e = get_list_entry(0xa566b4, s, i);
            uint32_t id = e & 0xfffu;
            if (CALL_CDECL(0x591d10, param1, id, (uint32_t)(uintptr_t)local_8) != 0)
                push_entry(get_list_entry(0xa566b4, s, i), 8);
        }
        break;
    }
    case 0x03f0: {
        for (uint32_t l = 0; l < 2u; l++) {
            uint32_t x = l ^ param1;
            uint32_t s = x & 1u;
            for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++) {
                uint32_t e = get_list_entry(0xa566f0, s, i);
                uint32_t id = e & 0xfffu;
                if ((uint16_t)CALL_CDECL(0x4025d0, id) < 0x15u &&
                    CALL_CDECL(0x599e00, x, i) != 0)
                    push_entry(get_list_entry(0xa566f0, s, i), 4);
            }
        }
        break;
    }
    case 0x03f3: {
        flag1 = 1;
        uint32_t s = (~param1) & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++) {
            uint32_t e = get_list_entry(0xa566f0, s, i);
            if (CALL_CDECL(0x402690, e & 0xfffu) != 0)
                push_entry(get_list_entry(0xa566f0, s, i), 4);
        }
        break;
    }
    case 0x03fa: {
        flag1 = 1;
        flag2 = 1;
        uint32_t s = (~param1) & 1u;
        uint32_t cnt = get_list_count(0xa55d69, s);
        uint32_t lim = cnt < 5u ? cnt : 5u;
        for (uint32_t i = 0; i < lim; i++)
            push_entry(get_list_entry(0xa56574, s, i), 2);
        break;
    }
    case 0x0400: {
        flag1 = 1;
        uint32_t s = (~param1) & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++)
            push_entry(get_list_entry(0xa566f0, s, i), 4);
        s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++)
            push_entry(get_list_entry(0xa566f0, s, i), 4);
        break;
    }
    case 0x0410: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d69, s); i++) {
            uint32_t e = get_list_entry(0xa56574, s, i);
            uint32_t r = (uint16_t)CALL_CDECL(0x4022e0, e & 0xfffu);
            if (r == 0x3ebu || r == 0x40au)
                push_entry(get_list_entry(0xa56574, s, i), 2);
        }
        break;
    }
    case 0x041e: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d69, s); i++) {
            uint32_t e = get_list_entry(0xa56574, s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL_CDECL(0x4025d0, id) < 0x15u &&
                (uint16_t)CALL_CDECL(0x4027b0, id) <= 0x5dcu &&
                CALL_CDECL(0x570b70, param1, id) != 0)
                push_entry(get_list_entry(0xa56574, s, i), 2);
        }
        break;
    }
    case 0x0439: {
        flag1 = 1;
        if (param3 == 0) {
            uint32_t s = param1 & 1u;
            for (uint32_t i = 0; i < get_list_count(0xa55d69, s); i++)
                push_entry(get_list_entry(0xa56574, s, i), 2);
        } else {
            uint32_t s = (~param1) & 1u;
            uint32_t cnt = get_list_count(0xa55d69, s);
            for (uint32_t k = 0; k < 5u; k++) {
                uint32_t word = *(uint16_t *)(0xa57814u + k * 2u);
                uint32_t idx = 0;
                if (cnt != 0) {
                    for (; idx < cnt; idx++) {
                        if ((get_list_entry(0xa56574, s, idx) & 0xfffu) == word)
                            break;
                    }
                }
                push_entry(get_list_entry(0xa56574, s, idx), 2);
            }
        }
        break;
    }
    case 0x0443: {
        uint32_t s = (~param1) & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++) {
            uint32_t e = get_list_entry(0xa566f0, s, i);
            if ((uint16_t)CALL_CDECL(0x4025d0, e & 0xfffu) == 0x16u)
                push_entry(get_list_entry(0xa566f0, s, i), 4);
        }
        break;
    }
    case 0x0447:
    case 0x0487:
    case 0x0488:
    case 0x05f0: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++) {
            uint32_t e = get_list_entry(0xa566f0, s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL_CDECL(0x4025d0, id) < 0x15u &&
                CALL_CDECL(0x599e00, param1, i) != 0)
                push_entry(get_list_entry(0xa566f0, s, i), 4);
        }
        break;
    }
    case 0x0454:
    case 0x0456:
    case 0x045d:
    case 0x045f:
    case 0x0460:
    case 0x0463: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d69, s); i++) {
            uint32_t e = get_list_entry(0xa56574, s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL_CDECL(0x4025d0, id) < 0x15u &&
                (uint16_t)CALL_CDECL(0x4027b0, id) <= 0x5dcu) {
                uint16_t r = (uint16_t)CALL_CDECL(0x402650, id);
                int ok = 0;
                switch (sel) {
                case 0x0454: ok = (r == 5); break;
                case 0x0456: ok = (r == 4); break;
                case 0x045d: ok = (r == 1); break;
                case 0x045f: ok = (r == 3); break;
                case 0x0460: ok = (r == 6); break;
                case 0x0463: ok = (r == 2); break;
                }
                if (CALL_CDECL(0x570b70, param1, id) != 0 && ok)
                    push_entry(get_list_entry(0xa56574, s, i), 2);
            }
        }
        break;
    }
    case 0x0455: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d69, s); i++) {
            uint32_t e = get_list_entry(0xa56574, s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL_CDECL(0x4025d0, id) < 0x15u &&
                (uint16_t)CALL_CDECL(0x402740, id) == 3u)
                push_entry(get_list_entry(0xa56574, s, i), 2);
        }
        break;
    }
    case 0x045a:
    case 0x045b:
    case 0x051b: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d69, s); i++) {
            uint32_t e = get_list_entry(0xa56574, s, i);
            if ((uint16_t)CALL_CDECL(0x4022e0, e & 0xfffu) == (uint16_t)param2)
                push_entry(get_list_entry(0xa56574, s, i), 2);
        }
        break;
    }
    case 0x045c: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++) {
            uint32_t e = get_list_entry(0xa566f0, s, i);
            uint32_t id = e & 0xfffu;
            if (CALL_CDECL(0x402690, id) != 0 &&
                CALL_CDECL(0x599e00, param1, i) != 0) {
                uint32_t x = ((e >> 12) & 1u) + ((e >> 24) & 0x7fu) * 2u;
                if (x != param3)
                    push_entry(get_list_entry(0xa566f0, s, i), 4);
            }
        }
        break;
    }
    case 0x0462: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d69, s); i++) {
            uint32_t e = get_list_entry(0xa56574, s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL_CDECL(0x4025d0, id) == 0x16u &&
                (uint16_t)CALL_CDECL(0x402700, id) == 6u)
                push_entry(get_list_entry(0xa56574, s, i), 2);
        }
        break;
    }
    case 0x047b: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++) {
            uint32_t e = get_list_entry(0xa566f0, s, i);
            uint32_t id = e & 0xfffu;
            if (CALL_CDECL(0x402690, id) != 0 &&
                (uint16_t)CALL_CDECL(0x4027b0, id) <= 0x5dcu &&
                CALL_CDECL(0x567990, id) == 0)
                push_entry(get_list_entry(0xa566f0, s, i), 4);
        }
        break;
    }
    case 0x04b2: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d69, s); i++) {
            uint32_t e = get_list_entry(0xa56574, s, i);
            if ((uint16_t)CALL_CDECL(0x4025d0, e & 0xfffu) == 0x16u)
                push_entry(get_list_entry(0xa56574, s, i), 2);
        }
        break;
    }
    case 0x04bc: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d69, s); i++) {
            uint32_t e = get_list_entry(0xa56574, s, i);
            uint32_t r = (uint16_t)CALL_CDECL(0x4022e0, e & 0xfffu);
            if (r == 0x22u || r == 0x4bau || r == 0x7f2u)
                push_entry(get_list_entry(0xa56574, s, i), 2);
        }
        break;
    }
    case 0x04d8: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d69, s); i++) {
            uint32_t e = get_list_entry(0xa56574, s, i);
            if ((uint16_t)CALL_CDECL(0x4022e0, e & 0xfffu) == 0x2eau)
                push_entry(get_list_entry(0xa56574, s, i), 2);
        }
        break;
    }
    case 0x04d9: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++) {
            uint32_t e = get_list_entry(0xa566f0, s, i);
            uint32_t r = (uint16_t)CALL_CDECL(0x4022e0, e & 0xfffu);
            if (r == 0x2eau || r == 0x4d8u)
                push_entry(get_list_entry(0xa566f0, s, i), 4);
        }
        break;
    }
    case 0x0526: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d69, s); i++) {
            uint32_t e = get_list_entry(0xa56574, s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL_CDECL(0x4025d0, id) == 10u) {
                uint32_t r = (uint32_t)(uint16_t)CALL_CDECL(0x4026c0, id);
                if (r == param3 && CALL_CDECL(0x570b70, param1, id) != 0)
                    push_entry(get_list_entry(0xa56574, s, i), 2);
            }
        }
        break;
    }
    case 0x0530: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d69, s); i++) {
            uint32_t e = get_list_entry(0xa56574, s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL_CDECL(0x4022e0, id) == 0x2fau) {
                uint32_t ptr = (uint32_t)(uintptr_t)((uint32_t *)(0xa56574u + side_off(s)) + i);
                if (CALL_CDECL(0x570be0, param1, ptr) == 0)
                    push_entry(get_list_entry(0xa56574, s, i), 2);
            }
        }
        break;
    }
    case 0x0586: {
        flag1 = 1;
        uint32_t s = (~param1) & 1u;
        for (uint32_t k = 0; k < 3u; k++) {
            uint32_t idx = *(uint16_t *)(0xa57814u + k * 2u);
            push_entry(get_list_entry(0xa56434, s, idx), 1);
        }
        break;
    }
    case 0x058d:
    case 0x0596:
    case 0x0599:
    case 0x05a4: {
        flag1 = 1;
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++) {
            uint32_t e = get_list_entry(0xa566f0, s, i);
            if (CALL_CDECL(0x402690, e & 0xfffu) != 0 && (e & 0x200000u) != 0)
                push_entry(get_list_entry(0xa566f0, s, i), 4);
        }
        break;
    }
    case 0x059f: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++) {
            uint32_t e = get_list_entry(0xa566f0, s, i);
            if ((uint16_t)CALL_CDECL(0x4025d0, e & 0xfffu) == 0x16u &&
                (get_list_entry(0xa566f0, s, i) & 0x400000u) != 0)
                push_entry(get_list_entry(0xa566f0, s, i), 4);
        }
        break;
    }
    case 0x05e7: {
        flag1 = 1;
        uint32_t s = (~param1) & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++) {
            uint32_t e = get_list_entry(0xa566f0, s, i);
            if (CALL_CDECL(0x402690, e & 0xfffu) != 0)
                push_entry(get_list_entry(0xa566f0, s, i), 4);
        }
        break;
    }
    case 0x05e9: {
        flag1 = 1;
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++) {
            uint32_t e = get_list_entry(0xa566f0, s, i);
            if ((uint16_t)CALL_CDECL(0x4025d0, e & 0xfffu) < 0x15u)
                push_entry(get_list_entry(0xa566f0, s, i), 4);
        }
        break;
    }
    case 0x05ea: {
        flag1 = 1;
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++) {
            uint32_t e = get_list_entry(0xa566f0, s, i);
            if ((uint16_t)CALL_CDECL(0x4025d0, e & 0xfffu) == 3u)
                push_entry(get_list_entry(0xa566f0, s, i), 4);
        }
        break;
    }
    case 0x05eb:
    case 0x05ec:
    case 0x05ed:
    case 0x05ee:
    case 0x05ef: {
        flag1 = 1;
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++) {
            uint32_t e = get_list_entry(0xa566f0, s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL_CDECL(0x4025d0, id) < 0x15u) {
                uint32_t tmp = CALL_CDECL(0x402460, param2);
                uint16_t a = (uint16_t)CALL_CDECL(0x402650, tmp);
                uint16_t b = (uint16_t)CALL_CDECL(0x402650, id);
                if (a == b)
                    push_entry(get_list_entry(0xa566f0, s, i), 4);
            }
        }
        break;
    }
    case 0x05f4: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++) {
            uint32_t e = get_list_entry(0xa566f0, s, i);
            if ((e & 0x180000u) == 0x100000u)
                push_entry(get_list_entry(0xa566f0, s, i), 4);
        }
        break;
    }
    case 0x05fc: {
        flag1 = 1;
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++) {
            uint32_t e = get_list_entry(0xa566f0, s, i);
            if ((uint16_t)CALL_CDECL(0x4025d0, e & 0xfffu) < 0x15u)
                push_entry(get_list_entry(0xa566f0, s, i), 4);
        }
        break;
    }
    case 0x060a: {
        int32_t k = (int32_t)CALL_CDECL(0x5919b0, param3) - 1;
        if (k >= 0) {
            uint32_t s = param1 & 1u;
            uint32_t local_flag = 0;
            do {
                int pushed = 0;
                if (get_list_count(0xa55d6a, s) != 0) {
                    for (uint32_t i = 0; i < get_list_count(0xa55d6a, s); i++) {
                        uint32_t e = get_list_entry(0xa566f0, s, i);
                        uint32_t id = e & 0xfffu;
                        if (CALL_CDECL(0x599e00, param1, i) != 0 &&
                            (get_list_entry(0xa566f0, s, i) & 0x180000u) != 0) {
                            uint32_t tmp = CALL_CDECL(0x5918c0, param3, (uint32_t)k);
                            if (CALL_CDECL(0x5674e0, id, tmp) != 0) {
                                uint32_t total = GAME_VAR(uint16_t, 0xa585a4);
                                uint32_t j = 0;
                                if (total != 0) {
                                    uint32_t *ids = (uint32_t *)0xa582a4;
                                    for (; j < total; j++) {
                                        if (ids[j] == get_list_entry(0xa566f0, s, i)) break;
                                    }
                                }
                                if (j == total) {
                                    push_entry(get_list_entry(0xa566f0, s, i), 4);
                                    pushed = 1;
                                    break;
                                }
                            }
                        }
                    }
                    if (!pushed && local_flag == 0) {
                        for (uint32_t i2 = 0; i2 < get_list_count(0xa55d6a, s); i2++) {
                            uint32_t e2 = get_list_entry(0xa566f0, s, i2);
                            uint32_t id2 = e2 & 0xfffu;
                            if (CALL_CDECL(0x599e00, param1, i2) != 0 &&
                                (get_list_entry(0xa566f0, s, i2) & 0x180000u) != 0) {
                                if (CALL_CDECL(0x568580, id2) != 0) {
                                    local_flag = 1;
                                    push_entry(get_list_entry(0xa566f0, s, i2), 4);
                                    break;
                                }
                            }
                        }
                    }
                }
                k--;
            } while (k >= 0);
        }
        break;
    }
    case 0x060d: {
        flag1 = 1;
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(0xa55d6c, s); i++) {
            uint32_t e = get_list_entry(0xa5686c, s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL_CDECL(0x4025d0, id) < 0x15u) {
                uint8_t b = *(uint8_t *)(0xa569e8u + side_off(s) + i * 2u);
                if (b != 0x80u)
                    push_entry(e, 0x10);
            }
        }
        break;
    }
    default:
        break;
    }

    {
        volatile uint16_t *count = (volatile uint16_t *)0xa585a4;
        if (*count == 0)
            return 0;

        uint32_t *ids = (uint32_t *)0xa582a4;
        uint16_t *types = (uint16_t *)0xa584a4;

        if (!flag1) {
            if (CALL_CDECL(0x569cb0, param1) == 0) {
                uint32_t i = 0;
                while (i < *count) {
                    if (CALL_CDECL(0x5675f0, ids[i] & 0xfffu) != 0) {
                        for (int32_t j = (int32_t)i; j < (int32_t)*count - 1; j++) {
                            ids[j] = ids[j + 1];
                            types[j] = types[j + 1];
                        }
                        (*count)--;
                    } else {
                        i++;
                    }
                }
            }
        }

        if (!flag2) {
            uint32_t i = 0;
            while (i < *count) {
                if (types[i] == 2 &&
                    CALL_CDECL(0x570be0, param1,
                               (uint32_t)(uintptr_t)(ids + i)) != 0) {
                    for (uint32_t j = i; j < *count; j++) {
                        ids[j] = ids[j + 1];
                        types[j] = types[j + 1];
                    }
                    (*count)--;
                } else {
                    i++;
                }
            }
        }

        return *count;
    }
}
