#include "../decomp.h"

/* scans two per-team tables for matching cards, posts events, and triggers card effects */
GAME_FN(0x578d00, CDECLCALL, void, sub_578d00,
        (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4))
{
    uint32_t p1 = param_1;
    uint32_t p2 = param_2;
    uint32_t p3 = param_3;
    uint32_t p4 = param_4;
    uint32_t group_off;
    uint32_t count = 0;
    uint32_t idx;
    uint32_t *arg1_slot;

    if (CALL(Field_CountActiveBoth, 0x453u) != 0) {
        CALL(sub_579020, p1, p2, p3, p4);
        return;
    }

    /* the original reuses its first argument slot as a scratch entry pointer */
    arg1_slot = (uint32_t *)((uint8_t *)guest_frame() + 0x10);
    group_off = (p1 & 1u) * 0xd44u;

    if ((GAME_VAR(uint16_t, Player_HandCount + group_off) & 0xff00u) != 0) {
        uint32_t base = Player_Deck + group_off;
        idx = 0;
        *arg1_slot = base;

        for (;;) {
            uint32_t entry_addr = base + idx * 4u;
            uint32_t low12 = GAME_VAR(uint16_t, entry_addr) & 0xfffu;
            uint32_t card_id = CALL(Card_FromKind, p2);
            uint32_t match = CALL(Card_SameName, low12, card_id, p2);

            if (match != 0) {
                uint32_t entry = GAME_VAR(uint32_t, entry_addr);

                if ((((entry >> 12) & 1u) ^ p1) == 0) {
                    if (p3 == 0 && count != 0) {
                        break;
                    }

                    count++;

                    {
                        uint32_t ev_entry = GAME_VAR(uint32_t, entry_addr);
                        uint32_t t = p1 & 1u;
                        uint32_t arg4 = (p4 != 0);
                        uint32_t high_byte = (uint32_t)(uint8_t)(
                            ((uint8_t)((ev_entry >> 24) & 0x7fu) << 1)
                            + (uint8_t)((entry >> 12) & 1u));
                        uint32_t low_byte = t | 0x1au;
                        uint32_t ev_p2 = (high_byte << 8) | low_byte;
                        uint32_t ev_p3 = t | 0x11cu;
                        uint32_t card_low = p2 & 0xffffu;

                        CALL(Event_Post_5b9170, 0x8eu, ev_p2, ev_p3, arg4);

                        if (card_low == 0x412u ||
                            card_low == 0x1deu ||
                            card_low == 0x4dau ||
                            (card_low == 0xc6u && p4 != 0)) {
                            uint32_t trigger_entry = GAME_VAR(uint32_t, entry_addr);
                            uint32_t index = ((trigger_entry >> 12) & 1u)
                                           + ((trigger_entry >> 24) & 0x7fu) * 2u;
                            uint32_t id = CALL(Card_FromKind, p2, index, 0);
                            uint32_t value = (id & 0xffffu)
                                           | (p1 << 31)
                                           | 0x3a4e0000u;

                            CALL(sub_5ba490, value, index, 0);
                        }
                    }
                }
            }

            idx++;
            *arg1_slot = base + idx * 4u;

            {
                uint32_t hdr = GAME_VAR(uint16_t, Player_HandCount + group_off);
                if (idx >= (hdr >> 8)) {
                    break;
                }
            }
        }
    }

    idx = 0;

    if ((GAME_VAR(uint16_t, Player_GraveCount + group_off) & 0xff00u) != 0) {
        uint32_t base = Player_Fusion + group_off;
        idx = 0;
        *arg1_slot = base;

        for (;;) {
            uint32_t entry_addr = base + idx * 4u;
            uint32_t low12 = GAME_VAR(uint16_t, entry_addr) & 0xfffu;
            uint32_t card_id = CALL(Card_FromKind, p2);
            uint32_t match = CALL(Card_SameName, low12, card_id, p2);

            if (match != 0) {
                if (p3 == 0 && count != 0) {
                    break;
                }

                count++;

                {
                    uint32_t entry = GAME_VAR(uint32_t, entry_addr);
                    uint32_t t = p1 & 1u;
                    uint32_t arg4 = (p4 != 0);
                    uint32_t high_byte = (uint32_t)(uint8_t)(
                        ((uint8_t)((entry >> 24) & 0x7fu) << 1)
                        + (uint8_t)((entry >> 12) & 1u));
                    uint32_t low_byte = t | 0x18u;
                    uint32_t ev_p2 = (high_byte << 8) | low_byte;
                    uint32_t ev_p3 = (p4 & 0xffff0000u) | t | 0x11cu;
                    uint32_t card_low = p2 & 0xffffu;

                    CALL(Event_Post_5b9170, 0x8eu, ev_p2, ev_p3, arg4);

                    if (card_low == 0x412u ||
                        card_low == 0x1deu ||
                        card_low == 0x4dau ||
                        (card_low == 0xc6u && p4 != 0)) {
                        uint32_t trigger_entry = GAME_VAR(uint32_t, entry_addr);
                        uint32_t index = ((trigger_entry >> 12) & 1u)
                                       + ((trigger_entry >> 24) & 0x7fu) * 2u;
                        uint32_t id = CALL(Card_FromKind, p2, index, 0);
                        uint32_t value = (id & 0xffffu)
                                       | (p1 << 31)
                                       | 0x3a4e0000u;

                        CALL(sub_5ba490, value, index, 0);
                    }
                }
            }

            idx++;
            *arg1_slot = base + idx * 4u;

            {
                uint32_t hdr = GAME_VAR(uint16_t, Player_GraveCount + group_off);
                if (idx >= (hdr >> 8)) {
                    break;
                }
            }
        }
    }

    CALL(sub_59d6e0, p1, count);
    {
        uint32_t flag = GAME_VAR(uint8_t, 0xa577fau) & 1u;
        CALL(sub_598590, flag, 0x1du, 0, p1, count);
    }
}
