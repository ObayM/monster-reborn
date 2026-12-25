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
    uint32_t cnt = Selection_Count;
    ((uint32_t *)ADDR(Selection_Cards))[cnt] = val;
    ((uint16_t *)ADDR(Selection_Marks))[cnt] = type;
    if (cnt < 0x7fu) cnt++;
    Selection_Count = (uint16_t)cnt;
}

GAME_FN(0x599e30, CDECLCALL, uint32_t, Selection_Build,
        (uint32_t param1, uint32_t param2, uint32_t param3)) {
    uint32_t sel = param2 & 0xffffu;
    int flag1 = 0;
    int flag2 = 0;
    uint32_t local_8[2];

    Selection_Count = 0;

    if (sel == 0xffffu) {
        uint32_t side = param1 & 1u;
        uint32_t type;
        uint32_t src_base;
        uint32_t src_count;

        switch (param3) {
        case 0x0c:
            type = 8;
            src_count = get_list_count(ADDR(Player_FusionCount), side);
            src_base = ADDR(Player_Fusion);
            break;
        case 0x0d:
            type = 2;
            src_count = get_list_count(ADDR(Player_DeckCount), side);
            src_base = ADDR(Player_Deck);
            break;
        case 0x0e:
            type = 4;
            src_count = get_list_count(ADDR(Player_GraveCount), side);
            src_base = ADDR(Player_Grave);
            break;
        case 0x0f:
            type = 0x10;
            src_count = get_list_count(ADDR(Player_BanishedCount), side);
            src_base = ADDR(Player_Banished);
            break;
        default:
            return 0;
        }

        Selection_Count = (uint16_t)src_count;
        /* the callees can change the count, so it is re-read everywhere */
        for (uint32_t i = 0; i < Selection_Count; i++) {
            uint32_t dst = (uint32_t)(uintptr_t)((uint32_t *)ADDR(Selection_Cards) + i);
            uint32_t src = (uint32_t)(uintptr_t)((uint32_t *)(src_base + side_off(side)) + i);
            CALL(Card_Copy, dst, src);
            ((uint16_t *)ADDR(Selection_Marks))[i] = (uint16_t)type;
        }
        return Selection_Count;
    }

    switch (sel) {
    case 0x000f: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_HandCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Hand), s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL(Card_Kind, id) == 0x4b2u)
                push_entry(get_list_entry(ADDR(Player_Hand), s, i), 1);
        }
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_DeckCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Deck), s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL(Card_Kind, id) == 0x4b2u)
                push_entry(get_list_entry(ADDR(Player_Deck), s, i), 2);
        }
        break;
    }
    case 0x002f: {
        flag1 = 1;
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_DeckCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Deck), s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL(Card_Type, id) < 0x15u &&
                (uint16_t)CALL(Card_Attack, id) <= 0x5dcu)
                push_entry(get_list_entry(ADDR(Player_Deck), s, i), 2);
        }
        break;
    }
    case 0x0065: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Grave), s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL(Card_Type, id) == 0x15u)
                push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
        }
        break;
    }
    case 0x00aa: {
        flag1 = 1;
        flag2 = 1;
        uint32_t s = param1 & 1u;
        uint32_t cnt = get_list_count(ADDR(Player_DeckCount), s);
        uint32_t lim = cnt < 5u ? cnt : 5u;
        for (uint32_t i = 0; i < lim; i++)
            push_entry(get_list_entry(ADDR(Player_Deck), s, i), 2);
        break;
    }
    case 0x013d: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_HandCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Hand), s, i);
            uint32_t r = (uint16_t)CALL(Card_Kind, e & 0xfffu);
            if (r > 0x3cu && (r < 0x3fu || r == 0x4e1u))
                push_entry(get_list_entry(ADDR(Player_Hand), s, i), 1);
        }
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_DeckCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Deck), s, i);
            uint32_t r = (uint16_t)CALL(Card_Kind, e & 0xfffu);
            if (r > 0x3cu && (r < 0x3fu || r == 0x4e1u))
                push_entry(get_list_entry(ADDR(Player_Deck), s, i), 2);
        }
        break;
    }
    case 0x0191: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Grave), s, i);
            uint32_t r = (uint16_t)CALL(Card_Kind, e & 0xfffu);
            if (r == 0x3ebu || r == 0x40au)
                push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
        }
        break;
    }
    case 0x01a3:
    case 0x01f9:
    case 0x05e8: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_FusionCount), s); i++)
            push_entry(get_list_entry(ADDR(Player_Fusion), s, i), 8);
        break;
    }
    case 0x01a8: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_DeckCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Deck), s, i);
            if ((uint16_t)CALL(Card_Kind, e & 0xfffu) == 0x1a8u)
                push_entry(get_list_entry(ADDR(Player_Deck), s, i), 2);
        }
        break;
    }
    case 0x01ab: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Grave), s, i);
            if ((uint16_t)CALL(Card_Type, e & 0xfffu) == 0x16u)
                push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
        }
        break;
    }
    case 0x023d: {
        flag1 = 1;
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_DeckCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Deck), s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL(Card_Type, id) < 0x15u &&
                (uint16_t)CALL(Card_Defense, id) <= 0x5dcu)
                push_entry(get_list_entry(ADDR(Player_Deck), s, i), 2);
        }
        break;
    }
    case 0x03b1: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_DeckCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Deck), s, i);
            uint32_t id = e & 0xfffu;
            if (CALL(Card_IsMonster, id) == 0) {
                uint32_t r = (uint16_t)CALL(Card_Kind, id);
                if (r < 0x605u || r > 0x608u)
                    push_entry(get_list_entry(ADDR(Player_Deck), s, i), 2);
            }
        }
        break;
    }
    case 0x03eb:
    case 0x040a:
    case 0x060b: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_FusionCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Fusion), s, i);
            uint32_t id = e & 0xfffu;
            if (CALL(Fusion_CanMake, param1, id, (uint32_t)(uintptr_t)local_8) != 0)
                push_entry(get_list_entry(ADDR(Player_Fusion), s, i), 8);
        }
        break;
    }
    case 0x03f0: {
        for (uint32_t l = 0; l < 2u; l++) {
            uint32_t x = l ^ param1;
            uint32_t s = x & 1u;
            for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++) {
                uint32_t e = get_list_entry(ADDR(Player_Grave), s, i);
                uint32_t id = e & 0xfffu;
                if ((uint16_t)CALL(Card_Type, id) < 0x15u &&
                    CALL(Grave_CanRevive, x, i) != 0)
                    push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
            }
        }
        break;
    }
    case 0x03f3: {
        flag1 = 1;
        uint32_t s = (~param1) & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Grave), s, i);
            if (CALL(Card_IsMonster, e & 0xfffu) != 0)
                push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
        }
        break;
    }
    case 0x03fa: {
        flag1 = 1;
        flag2 = 1;
        uint32_t s = (~param1) & 1u;
        uint32_t cnt = get_list_count(ADDR(Player_DeckCount), s);
        uint32_t lim = cnt < 5u ? cnt : 5u;
        for (uint32_t i = 0; i < lim; i++)
            push_entry(get_list_entry(ADDR(Player_Deck), s, i), 2);
        break;
    }
    case 0x0400: {
        flag1 = 1;
        uint32_t s = (~param1) & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++)
            push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
        s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++)
            push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
        break;
    }
    case 0x0410: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_DeckCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Deck), s, i);
            uint32_t r = (uint16_t)CALL(Card_Kind, e & 0xfffu);
            if (r == 0x3ebu || r == 0x40au)
                push_entry(get_list_entry(ADDR(Player_Deck), s, i), 2);
        }
        break;
    }
    case 0x041e: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_DeckCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Deck), s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL(Card_Type, id) < 0x15u &&
                (uint16_t)CALL(Card_Attack, id) <= 0x5dcu &&
                CALL(Player_CanSummonSpecially, param1, id) != 0)
                push_entry(get_list_entry(ADDR(Player_Deck), s, i), 2);
        }
        break;
    }
    case 0x0439: {
        flag1 = 1;
        if (param3 == 0) {
            uint32_t s = param1 & 1u;
            for (uint32_t i = 0; i < get_list_count(ADDR(Player_DeckCount), s); i++)
                push_entry(get_list_entry(ADDR(Player_Deck), s, i), 2);
        } else {
            uint32_t s = (~param1) & 1u;
            uint32_t cnt = get_list_count(ADDR(Player_DeckCount), s);
            for (uint32_t k = 0; k < 5u; k++) {
                uint32_t word = *(uint16_t *)(ADDR(Question_Arg2) + k * 2u);
                uint32_t idx = 0;
                if (cnt != 0) {
                    for (; idx < cnt; idx++) {
                        if ((get_list_entry(ADDR(Player_Deck), s, idx) & 0xfffu) == word)
                            break;
                    }
                }
                push_entry(get_list_entry(ADDR(Player_Deck), s, idx), 2);
            }
        }
        break;
    }
    case 0x0443: {
        uint32_t s = (~param1) & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Grave), s, i);
            if ((uint16_t)CALL(Card_Type, e & 0xfffu) == 0x16u)
                push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
        }
        break;
    }
    case 0x0447:
    case 0x0487:
    case 0x0488:
    case 0x05f0: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Grave), s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL(Card_Type, id) < 0x15u &&
                CALL(Grave_CanRevive, param1, i) != 0)
                push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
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
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_DeckCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Deck), s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL(Card_Type, id) < 0x15u &&
                (uint16_t)CALL(Card_Attack, id) <= 0x5dcu) {
                uint16_t r = (uint16_t)CALL(Card_Attribute, id);
                int ok = 0;
                switch (sel) {
                case 0x0454: ok = (r == 5); break;
                case 0x0456: ok = (r == 4); break;
                case 0x045d: ok = (r == 1); break;
                case 0x045f: ok = (r == 3); break;
                case 0x0460: ok = (r == 6); break;
                case 0x0463: ok = (r == 2); break;
                }
                if (CALL(Player_CanSummonSpecially, param1, id) != 0 && ok)
                    push_entry(get_list_entry(ADDR(Player_Deck), s, i), 2);
            }
        }
        break;
    }
    case 0x0455: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_DeckCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Deck), s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL(Card_Type, id) < 0x15u &&
                (uint16_t)CALL(Card_Frame, id) == 3u)
                push_entry(get_list_entry(ADDR(Player_Deck), s, i), 2);
        }
        break;
    }
    case 0x045a:
    case 0x045b:
    case 0x051b: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_DeckCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Deck), s, i);
            if ((uint16_t)CALL(Card_Kind, e & 0xfffu) == (uint16_t)param2)
                push_entry(get_list_entry(ADDR(Player_Deck), s, i), 2);
        }
        break;
    }
    case 0x045c: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Grave), s, i);
            uint32_t id = e & 0xfffu;
            if (CALL(Card_IsMonster, id) != 0 &&
                CALL(Grave_CanRevive, param1, i) != 0) {
                uint32_t x = ((e >> 12) & 1u) + ((e >> 24) & 0x7fu) * 2u;
                if (x != param3)
                    push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
            }
        }
        break;
    }
    case 0x0462: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_DeckCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Deck), s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL(Card_Type, id) == 0x16u &&
                (uint16_t)CALL(Card_SpellIcon, id) == 6u)
                push_entry(get_list_entry(ADDR(Player_Deck), s, i), 2);
        }
        break;
    }
    case 0x047b: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Grave), s, i);
            uint32_t id = e & 0xfffu;
            if (CALL(Card_IsMonster, id) != 0 &&
                (uint16_t)CALL(Card_Attack, id) <= 0x5dcu &&
                CALL(Card_IsEffectMonster, id) == 0)
                push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
        }
        break;
    }
    case 0x04b2: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_DeckCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Deck), s, i);
            if ((uint16_t)CALL(Card_Type, e & 0xfffu) == 0x16u)
                push_entry(get_list_entry(ADDR(Player_Deck), s, i), 2);
        }
        break;
    }
    case 0x04bc: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_DeckCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Deck), s, i);
            uint32_t r = (uint16_t)CALL(Card_Kind, e & 0xfffu);
            if (r == 0x22u || r == 0x4bau || r == 0x7f2u)
                push_entry(get_list_entry(ADDR(Player_Deck), s, i), 2);
        }
        break;
    }
    case 0x04d8: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_DeckCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Deck), s, i);
            if ((uint16_t)CALL(Card_Kind, e & 0xfffu) == 0x2eau)
                push_entry(get_list_entry(ADDR(Player_Deck), s, i), 2);
        }
        break;
    }
    case 0x04d9: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Grave), s, i);
            uint32_t r = (uint16_t)CALL(Card_Kind, e & 0xfffu);
            if (r == 0x2eau || r == 0x4d8u)
                push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
        }
        break;
    }
    case 0x0526: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_DeckCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Deck), s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL(Card_Type, id) == 10u) {
                uint32_t r = (uint32_t)(uint16_t)CALL(Card_Level, id);
                if (r == param3 && CALL(Player_CanSummonSpecially, param1, id) != 0)
                    push_entry(get_list_entry(ADDR(Player_Deck), s, i), 2);
            }
        }
        break;
    }
    case 0x0530: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_DeckCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Deck), s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL(Card_Kind, id) == 0x2fau) {
                uint32_t ptr = (uint32_t)(uintptr_t)((uint32_t *)(ADDR(Player_Deck) + side_off(s)) + i);
                if (CALL(Hand_IsParasite, param1, ptr) == 0)
                    push_entry(get_list_entry(ADDR(Player_Deck), s, i), 2);
            }
        }
        break;
    }
    case 0x0586: {
        flag1 = 1;
        uint32_t s = (~param1) & 1u;
        for (uint32_t k = 0; k < 3u; k++) {
            uint32_t idx = *(uint16_t *)(ADDR(Question_Arg2) + k * 2u);
            push_entry(get_list_entry(ADDR(Player_Hand), s, idx), 1);
        }
        break;
    }
    case 0x058d:
    case 0x0596:
    case 0x0599:
    case 0x05a4: {
        flag1 = 1;
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Grave), s, i);
            if (CALL(Card_IsMonster, e & 0xfffu) != 0 && (e & 0x200000u) != 0)
                push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
        }
        break;
    }
    case 0x059f: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Grave), s, i);
            if ((uint16_t)CALL(Card_Type, e & 0xfffu) == 0x16u &&
                (get_list_entry(ADDR(Player_Grave), s, i) & 0x400000u) != 0)
                push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
        }
        break;
    }
    case 0x05e7: {
        flag1 = 1;
        uint32_t s = (~param1) & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Grave), s, i);
            if (CALL(Card_IsMonster, e & 0xfffu) != 0)
                push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
        }
        break;
    }
    case 0x05e9: {
        flag1 = 1;
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Grave), s, i);
            if ((uint16_t)CALL(Card_Type, e & 0xfffu) < 0x15u)
                push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
        }
        break;
    }
    case 0x05ea: {
        flag1 = 1;
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Grave), s, i);
            if ((uint16_t)CALL(Card_Type, e & 0xfffu) == 3u)
                push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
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
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Grave), s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL(Card_Type, id) < 0x15u) {
                uint32_t tmp = CALL(Card_FromKind, param2);
                uint16_t a = (uint16_t)CALL(Card_Attribute, tmp);
                uint16_t b = (uint16_t)CALL(Card_Attribute, id);
                if (a == b)
                    push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
            }
        }
        break;
    }
    case 0x05f4: {
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Grave), s, i);
            if ((e & 0x180000u) == 0x100000u)
                push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
        }
        break;
    }
    case 0x05fc: {
        flag1 = 1;
        uint32_t s = param1 & 1u;
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Grave), s, i);
            if ((uint16_t)CALL(Card_Type, e & 0xfffu) < 0x15u)
                push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
        }
        break;
    }
    case 0x060a: {
        int32_t k = (int32_t)CALL(Fusion_CountMaterials, param3) - 1;
        if (k >= 0) {
            uint32_t s = param1 & 1u;
            uint32_t local_flag = 0;
            do {
                int pushed = 0;
                if (get_list_count(ADDR(Player_GraveCount), s) != 0) {
                    for (uint32_t i = 0; i < get_list_count(ADDR(Player_GraveCount), s); i++) {
                        uint32_t e = get_list_entry(ADDR(Player_Grave), s, i);
                        uint32_t id = e & 0xfffu;
                        if (CALL(Grave_CanRevive, param1, i) != 0 &&
                            (get_list_entry(ADDR(Player_Grave), s, i) & 0x180000u) != 0) {
                            uint32_t tmp = CALL(Fusion_GetMaterial, param3, (uint32_t)k);
                            if (CALL(Card_SameName, id, tmp) != 0) {
                                uint32_t total = Selection_Count;
                                uint32_t j = 0;
                                if (total != 0) {
                                    uint32_t *ids = (uint32_t *)ADDR(Selection_Cards);
                                    for (; j < total; j++) {
                                        if (ids[j] == get_list_entry(ADDR(Player_Grave), s, i)) break;
                                    }
                                }
                                if (j == total) {
                                    push_entry(get_list_entry(ADDR(Player_Grave), s, i), 4);
                                    pushed = 1;
                                    break;
                                }
                            }
                        }
                    }
                    if (!pushed && local_flag == 0) {
                        for (uint32_t i2 = 0; i2 < get_list_count(ADDR(Player_GraveCount), s); i2++) {
                            uint32_t e2 = get_list_entry(ADDR(Player_Grave), s, i2);
                            uint32_t id2 = e2 & 0xfffu;
                            if (CALL(Grave_CanRevive, param1, i2) != 0 &&
                                (get_list_entry(ADDR(Player_Grave), s, i2) & 0x180000u) != 0) {
                                if (CALL(Card_IsFusionSubstitute, id2) != 0) {
                                    local_flag = 1;
                                    push_entry(get_list_entry(ADDR(Player_Grave), s, i2), 4);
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
        for (uint32_t i = 0; i < get_list_count(ADDR(Player_BanishedCount), s); i++) {
            uint32_t e = get_list_entry(ADDR(Player_Banished), s, i);
            uint32_t id = e & 0xfffu;
            if ((uint16_t)CALL(Card_Type, id) < 0x15u) {
                uint8_t b = *(uint8_t *)(ADDR(Player_BanishedHow) + side_off(s) + i * 2u);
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
        volatile uint16_t *count = (volatile uint16_t *)ADDR(Selection_Count);
        if (*count == 0)
            return 0;

        uint32_t *ids = (uint32_t *)ADDR(Selection_Cards);
        uint16_t *types = (uint16_t *)ADDR(Selection_Marks);

        if (!flag1) {
            if (CALL(Player_HasToonWorld, param1) == 0) {
                uint32_t i = 0;
                while (i < *count) {
                    if (CALL(Card_IsToon, ids[i] & 0xfffu) != 0) {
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
                    CALL(Hand_IsParasite, param1,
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
