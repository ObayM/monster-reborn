#include "../decomp.h"

static uint32_t table_read32(uint32_t off) {
    return GAME_VAR(uint32_t, Place_Card + off);
}

static uint16_t table_read16(uint32_t off) {
    return GAME_VAR(uint16_t, Place_Card + off);
}

static uint8_t table_read8(uint32_t off) {
    return GAME_VAR(uint8_t, Place_Card + off);
}

static void advance_state(void) {
    uint32_t v = GAME_VAR(uint32_t, Duel_PhaseStep);
    uint8_t lo = GAME_VAR(uint8_t, Duel_PhaseStep);
    v = v + 1u;
    uint32_t x = (v ^ (uint32_t)lo) & 0xffu;
    GAME_VAR(uint16_t, Duel_PhaseStep) =
        (uint16_t)(GAME_VAR(uint16_t, Duel_PhaseStep) ^ (uint16_t)x);
}

GAME_FN(0x5a22c0, CDECLCALL, uint32_t, BattleStep_FlipTarget, (void)) {
    uint32_t s0 = GAME_VAR(uint32_t, Battle_State);
    uint16_t low0 = (uint16_t)s0;

    uint32_t bit0 = low0 & 1u;
    uint32_t bit1 = (low0 >> 1) & 1u;
    uint32_t bits8 = (low0 >> 8) & 7u;
    uint32_t bits11 = (low0 >> 11) & 7u;

    uint32_t off1 = bits8 * 0x90u + bit0 * 0xd44u;
    uint32_t entry1 = table_read32(off1);
    uint32_t entry1_low = entry1 & 0xfffu;

    uint32_t off2 = bits11 * 0x90u + bit1 * 0xd44u;
    uint32_t entry2 = table_read32(off2);
    uint32_t entry2_low = entry2 & 0xfffu;

    uint32_t packed = (((bits11 << 8) | bit1) << 16) |
                      ((bits8 << 8) | bit0);

    uint32_t sw = GAME_VAR(uint8_t, Duel_PhaseStep);

    switch (sw) {
    case 0:
        CALL(Duel_ChangeFlag, 0u, 1u);
        {
            uint32_t s = GAME_VAR(uint32_t, Battle_State);
            uint32_t a1 = (s << 15) | 0x35u;
            uint32_t a2 = (uint32_t)GAME_VAR(uint8_t, Battle_Places) & 7u;
            CALL(Event_Post, a1, a2, 1u, 0u);
        }
        break;

    case 1:
        {
            uint8_t dl = GAME_VAR(uint8_t, Battle_State);
            GAME_VAR(uint16_t, Battle_FlippedCard) = 0;
            if ((dl & 4u) == 0 && (table_read8(off2 + 6u) & 2u) == 0) {
                CALL(Place_TurnOver, bit1, bits11, 0u, 0u);

                uint32_t s = GAME_VAR(uint32_t, Battle_State);
                uint16_t low = (uint16_t)s;
                uint32_t b1 = (low >> 1) & 1u;
                uint32_t b11 = (low >> 11) & 7u;
                uint32_t off = b11 * 0x90u + b1 * 0xd44u;
                uint32_t val = (uint32_t)(table_read16(off) & 0xfffu);
                CALL(Event_ShowFlip, b1, val);

                s = GAME_VAR(uint32_t, Battle_State);
                low = (uint16_t)s;
                b1 = (low >> 1) & 1u;
                b11 = (low >> 11) & 7u;
                off = b11 * 0x90u + b1 * 0xd44u;
                val = (uint32_t)(table_read16(off) & 0xfffu);
                GAME_VAR(uint16_t, Battle_FlippedCard) = (uint16_t)val;
            }
        }
        break;

    case 2:
        {
            uint32_t cnt1 = ((entry1 >> 12) & 1u) +
                            ((entry1 >> 24) & 0x7fu) * 2u;
            if (CALL(Card_IsProhibited, entry1_low, cnt1) == 0) {
                if ((uint16_t)CALL(Card_Kind, entry1_low) == 0x540u) {
                    uint32_t s = GAME_VAR(uint32_t, Battle_State);
                    uint32_t a1 = (s << 15) | 0x94u;
                    uint32_t a2 = (uint32_t)GAME_VAR(uint8_t, Battle_Places) & 7u;
                    CALL(Event_Post, a1, a2, 0u, 0u);
                }
            }

            if ((GAME_VAR(uint8_t, Battle_State) & 4u) == 0) {
                uint32_t s = GAME_VAR(uint32_t, Battle_State);
                uint16_t low = (uint16_t)s;
                uint32_t b1 = (low >> 1) & 1u;
                uint32_t b11 = (low >> 11) & 7u;
                uint32_t off = b11 * 0x90u + b1 * 0xd44u;
                uint32_t ent = table_read32(off);
                uint32_t cnt2 = ((ent >> 12) & 1u) +
                                ((ent >> 24) & 0x7fu) * 2u;

                if (CALL(Card_IsProhibited, entry2_low, cnt2) == 0) {
                    if ((uint16_t)CALL(Card_Kind, entry2_low) == 0x4b1u) {
                        s = GAME_VAR(uint32_t, Battle_State);
                        low = (uint16_t)s;
                        b1 = (low >> 1) & 1u;
                        b11 = (low >> 11) & 7u;
                        off = b11 * 0x90u + b1 * 0xd44u;

                        if ((table_read8(off + 6u) & 1u) != 0) {
                            uint32_t packed10 = (b11 << 8) | b1;
                            uint32_t elow = (uint32_t)(table_read16(off) & 0xfffu);
                            CALL(Event_AddLink, b1, elow, packed10, 3u);
                        }
                    }
                }
            }

            if ((GAME_VAR(uint8_t, Battle_State) & 0x40u) != 0) {
                return 1u;
            }
        }
        break;

    case 3:
        {
            uint8_t al = GAME_VAR(uint8_t, Battle_State);
            uint8_t dl = (uint8_t)(low0 >> 1);

            if ((al & 4u) == 0 && (((dl ^ al) & 1u) != 0)) {
                uint32_t card = (uint32_t)(table_read16(off2) & 0xfffu);
                uint32_t id = (uint16_t)CALL(Card_Kind, card);
                int accepted = 0;

                if (id > 0x4dbu) {
                    if (id == 0x5f2u) {
                        accepted = 1;
                    }
                } else if (id == 0x4dbu || id == 0x2dfu || id == 0x492u) {
                    if (GAME_VAR(uint16_t, Battle_FlippedCard) != 0) {
                        accepted = 1;
                    }
                }

                if (accepted) {
                    uint32_t s = GAME_VAR(uint32_t, Battle_State);
                    uint16_t low = (uint16_t)s;
                    uint32_t b1 = (low >> 1) & 1u;
                    uint32_t b11 = (low >> 11) & 7u;
                    uint32_t off = b11 * 0x90u + b1 * 0xd44u;
                    uint32_t ent = table_read32(off);
                    uint32_t cnt = ((ent >> 12) & 1u) +
                                   ((ent >> 24) & 0x7fu) * 2u;
                    uint32_t a1 = (((((low & 0xfffeu) << 14) | b11 | 0x2620u) << 16) |
                                   (ent & 0xfffu));
                    CALL(Effect_Queue, a1, cnt, packed);
                }
            }

            {
                uint32_t a = (uint32_t)GAME_VAR(uint8_t, Duel_Phase) & 1u;
                CALL(Trigger_Post, a, 0x13u, packed);
            }
        }
        break;

    default:
        return 1u;
    }

    advance_state();
    return 0u;
}
