#include "../decomp.h"

/* takes the life points, asks about Kuriboh in the hand first */
GAME_FN(0x5a2990, CDECLCALL, uint32_t, BattleStep_Damage, (uint32_t p))
{
    uint32_t flags40 = GAME_VAR(uint32_t, Battle_State);
    uint32_t off = p << 4;
    uint8_t *recP = (uint8_t *)(Battle_Fighters + off);
    uint8_t *recOpp = (uint8_t *)(0x00a57854u - off);
    uint32_t bit1 = (flags40 >> 1) & 1u;
    uint32_t st = (uint32_t)GAME_VAR(uint16_t, Duel_PhaseStep) & 0xffu;

    if (st > 0x0bu) {
        return 1;
    }

    switch (st) {
    case 0: {
        if ((flags40 & 0x40u) != 0) {
            break;
        }
        {
            uint32_t oppBit = ((uint32_t)FIELD(uint8_t, recOpp, 0) >> 6) & 1u;
            if ((oppBit ^ bit1) != (1u - p)) {
                break;
            }
            if (FIELD(uint32_t, recOpp, 0x0c) == 0) {
                break;
            }
            {
                uint32_t row = (0xffffffffu - p) & 1u;
                uint32_t rowOff = row * 0xd44u;
                uint8_t *countPtr = (uint8_t *)(Player_HandCount + rowOff);
                uint32_t *cards;
                uint32_t i;

                if (*countPtr == 0) {
                    break;
                }

                cards = (uint32_t *)(Player_Hand + rowOff);
                i = 0;
                for (;;) {
                    uint32_t raw = cards[i];
                    uint32_t id = raw & 0xfffu;
                    uint32_t r = CALL(Card_Kind, id);
                    uint32_t matched = ((uint16_t)r == 0x39u);

                    if (!matched) {
                        id = cards[i] & 0xfffu;
                        r = CALL(Card_Kind, id);
                        matched = ((uint16_t)r == 0x76du);
                    }

                    if (matched) {
                        uint32_t raw2 = cards[i];
                        uint32_t id2 = raw2 & 0xfffu;
                        uint8_t pkt[20];
                        uint32_t parity = (0xffffu - p) & 1u;
                        uint32_t top = (raw2 >> 24) & 0x7fu;
                        uint32_t bit12 = (raw2 >> 12) & 1u;
                        uint32_t dx;

                        FIELD(uint32_t, pkt, 0x06) = 0;
                        FIELD(uint16_t, pkt, 0x00) = (uint16_t)id2;
                        FIELD(uint32_t, pkt, 0x0a) = 0;
                        FIELD(uint32_t, pkt, 0x0e) = 0;
                        FIELD(uint32_t, pkt, 0x02) = 0;
                        FIELD(uint16_t, pkt, 0x12) = 0;

                        FIELD(uint16_t, pkt, 0x02) =
                            (uint16_t)((parity & 0xffd7u) | 0x16u);

                        dx = (((bit12 + top * 2u) << 5) ^
                              FIELD(uint32_t, pkt, 0x04)) & 0x1fe0u;
                        FIELD(uint16_t, pkt, 0x04) =
                            (uint16_t)(FIELD(uint16_t, pkt, 0x04) ^ (uint16_t)dx);

                        FIELD(uint16_t, pkt, 0x02) =
                            (uint16_t)((FIELD(uint32_t, pkt, 0x02) & 0xc37fu) |
                                       0x340u);

                        if (CALL(Effect_CanUse, (uint32_t)pkt, 0) != 0) {
                            uint16_t old = GAME_VAR(uint16_t, Duel_PhaseStep);
                            GAME_VAR(uint16_t, Duel_PhaseStep) =
                                (uint16_t)(((uint32_t)old & 0xff0au) | 0x0au);
                            return 0;
                        }
                    }

                    ++i;
                    if (!(i < (uint32_t)*countPtr)) {
                        break;
                    }
                }
            }
        }
        break;
    }

    case 1: {
        uint32_t a1, a2;

        CALL(Trigger_Hold);

        a1 = (((uint32_t)FIELD(uint8_t, recP, 0) >> 6) & 1u) ^ p;
        a2 = FIELD(uint32_t, recP, 0x0c);
        CALL(Battle_DealDamage, a1, a2, (uint32_t)recOpp, (uint32_t)recP);

        a1 = (((uint32_t)FIELD(uint8_t, recOpp, 0) >> 6) & 1u) ^ bit1;
        a2 = FIELD(uint32_t, recOpp, 0x0c);
        CALL(Battle_DealDamage, a1, a2, (uint32_t)recP, (uint32_t)recOpp);

        CALL(Trigger_Release);
        break;
    }

    case 2:
        CALL(Field_RunOrichalcosShunoros);
        break;

    case 10:
        CALL(Question_YesNo, bit1, 0x39u);
        break;

    case 11: {
        if (GAME_VAR(uint16_t, Question_Result) != 0) {
            uint32_t row = bit1 & 1u;
            uint32_t rowOff = row * 0xd44u;
            uint8_t *countPtr = (uint8_t *)(Player_HandCount + rowOff);

            if (*countPtr != 0) {
                uint32_t *cards = (uint32_t *)(Player_Hand + rowOff);
                uint32_t *argslot =
                    (uint32_t *)((uint8_t *)guest_frame() + 0x30u);
                uint32_t i = 0;

                *argslot = Player_Hand + rowOff;
                for (;;) {
                    uint32_t raw = cards[i];
                    uint32_t id = raw & 0xfffu;
                    uint32_t r = CALL(Card_Kind, id);
                    uint32_t matched = ((uint16_t)r == 0x39u);

                    if (!matched) {
                        r = CALL(Card_Kind, id);
                        matched = ((uint16_t)r == 0x76du);
                    }

                    if (matched) {
                        uint32_t raw2 = cards[i];
                        uint32_t top = (raw2 >> 24) & 0x7fu;
                        uint32_t bit12 = (raw2 >> 12) & 1u;
                        uint32_t value = bit12 + top * 2u;
                        uint32_t ev = bit1 ? 0x80eau : 0x00eau;

                        CALL(Event_ShowEffectAt, bit1, 0x0bu, id, value);
                        FIELD(uint32_t, recOpp, 0x0c) = 0;
                        CALL(Event_Post, ev, 0, 0, 0);
                        CALL(Hand_Use, bit1, i);
                        CALL(Player_PayChainEnergy, bit1);
                        break;
                    }

                    ++i;
                    *argslot = Player_Hand + rowOff + i * 4u;
                    if (!(i < (uint32_t)*countPtr)) {
                        break;
                    }
                }
            }
        }
        {
            uint16_t old = GAME_VAR(uint16_t, Duel_PhaseStep);
            GAME_VAR(uint16_t, Duel_PhaseStep) =
                (uint16_t)(((uint32_t)old & 0xff01u) | 1u);
        }
        return 0;
    }

    default:
        return 1;
    }

    {
        uint16_t old = GAME_VAR(uint16_t, Duel_PhaseStep);
        GAME_VAR(uint16_t, Duel_PhaseStep) =
            (uint16_t)(((uint32_t)old & 0xff00u) |
                       ((((uint32_t)old) + 1u) & 0xffu));
        return 0;
    }
}
