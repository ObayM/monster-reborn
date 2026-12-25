#include "../decomp.h"

static uint32_t CardSlotAddr_5a31a0(uint32_t group, uint32_t t) {
    return Place_Card + group * 0x90u + t * 0xd44u;
}
static uint8_t Read8_5a31a0(uint32_t addr) {
    return *(volatile uint8_t *)(uintptr_t)addr;
}
static uint16_t Read16_5a31a0(uint32_t addr) {
    return *(volatile uint16_t *)(uintptr_t)addr;
}
static uint32_t Read32_5a31a0(uint32_t addr) {
    return *(volatile uint32_t *)(uintptr_t)addr;
}

/* the beaten ones go to the graveyard */
GAME_FN(0x5a31a0, CDECLCALL, uint32_t, BattleStep_Destroy, (uint32_t P)) {
    uint32_t g0 = GAME_VAR(uint32_t, Battle_State);
    uint32_t p16 = P << 4;
    uint32_t w1 = Read16_5a31a0(Battle_Fighters + p16);
    uint32_t u13 = (g0 >> 1) & 1u;
    uint32_t ptr2 = 0xa57854u - p16;
    uint32_t w2 = Read16_5a31a0(ptr2);
    uint32_t group1 = (w1 >> 1) & 7u;
    uint32_t group2 = (w2 >> 1) & 7u;
    uint32_t pp1_addr, pp2_addr;

    if (w1 & 0x10u)
        pp1_addr = Battle_AttackerCard;
    else
        pp1_addr = CardSlotAddr_5a31a0(group1, P & 1u);

    if (w2 & 0x10u)
        pp2_addr = Battle_TargetCard;
    else
        pp2_addr = CardSlotAddr_5a31a0(group2, u13 & 1u);

    uint32_t b1 = 0;
    if (w1 & 0x10u)
        b1 = ((GAME_VAR(uint32_t, Battle_AttackerCard) & 0xfffu) != 0) ? 1u : 0u;

    uint32_t b2 = 0;
    if (w2 & 0x10u)
        b2 = ((GAME_VAR(uint32_t, Battle_TargetCard) & 0xfffu) != 0) ? 1u : 0u;

    uint32_t slot1 = Read32_5a31a0(CardSlotAddr_5a31a0(group1, P & 1u));
    uint32_t b16 = ((((slot1 >> 12) & 1u) + (((slot1 >> 24) & 0x7fu) * 2u)) == (w1 >> 8)) ? 1u : 0u;

    uint32_t slot2 = Read32_5a31a0(CardSlotAddr_5a31a0(group2, u13 & 1u));
    uint32_t b17 = ((((slot2 >> 12) & 1u) + (((slot2 >> 24) & 0x7fu) * 2u)) == (w2 >> 8)) ? 1u : 0u;

    if ((g0 & 4u) != 0)
        return 1u;

    uint32_t state = GAME_VAR(uint32_t, Duel_PhaseStep) & 0xffu;
    if (state != 0u && state != 1u)
        return 1u;

    if (state == 1u) {
        CALL(Trigger_Hold);

        uint32_t w1b = Read16_5a31a0(Battle_Fighters + p16);
        if (w1b & 0x10u) {
            uint32_t payload = ((((u13 << 9) | (w1b & 0x2eu) | (P & 1u) | 0x1c0u) << 8) | (w1b >> 8));
            uint32_t c1 = Read16_5a31a0(0xa57846u + p16);
            uint32_t r1 = CALL(Card_Kind, c1);
            uint32_t i8;
            uint32_t resolved = 0;

            if ((uint16_t)r1 >= 0x780u) {
                uint32_t arg2 = (r1 & 0xffff0000u) | c1;
                uint32_t r2 = CALL(Card_Kind, arg2);
                if ((uint16_t)r2 <= 0x783u) {
                    i8 = 15u;
                    resolved = 1u;
                }
            }
            if (!resolved) {
                int32_t q = (int32_t)CALL(Field_CountActiveBoth, 0x453u);
                i8 = (q > 0) ? 15u : 14u;
            }

            payload = (payload & 0xffc3ffffu) | ((i8 & 0xfu) << 18);
            uint32_t a1 = (payload >> 8) & 1u;
            uint32_t a2 = (payload >> 9) & 0xfu;
            uint32_t a4 = (P != u13) ? 1u : 0u;
            CALL(Monster_DestroyInBattle, a1, a2, pp1_addr, a4, payload);
        }

        uint32_t w2b = Read16_5a31a0(ptr2);
        if (w2b & 0x10u) {
            uint32_t payload = (((((P & 1u) << 9) | (w2b & 0x2eu) | u13 | 0x1c0u) << 8) | (w2b >> 8));
            uint32_t c2 = Read16_5a31a0(ptr2 + 2u);
            uint32_t arg1 = (ptr2 & 0xffff0000u) | c2;
            uint32_t r1 = CALL(Card_Kind, arg1);
            uint32_t i8;
            uint32_t resolved = 0;

            if ((uint16_t)r1 >= 0x780u) {
                uint32_t arg2 = (r1 & 0xffff0000u) | c2;
                uint32_t r2 = CALL(Card_Kind, arg2);
                if ((uint16_t)r2 <= 0x783u) {
                    i8 = 15u;
                    resolved = 1u;
                }
            }
            if (!resolved) {
                int32_t q = (int32_t)CALL(Field_CountActiveBoth, 0x453u);
                i8 = (q > 0) ? 15u : 14u;
            }

            payload = (payload & 0xffc3ffffu) | ((i8 & 0xfu) << 18);
            uint32_t a1 = (payload >> 8) & 1u;
            uint32_t a2 = (payload >> 9) & 0xfu;
            uint32_t a4 = (P != u13) ? 1u : 0u;
            CALL(Monster_DestroyInBattle, a1, a2, pp2_addr, a4, payload);
        }

        uint32_t g = GAME_VAR(uint32_t, Battle_State);
        uint32_t arg2 = (g >> 8) & 7u;
        if (CALL(Place_HasMark, P, arg2, 0x2dau) != 0) {
            uint32_t g2 = GAME_VAR(uint32_t, Battle_State);
            uint32_t arg2b = (g2 >> 8) & 7u;
            uint32_t lu = CALL(Place_FindAbsorbed, P, arg2b);
            if ((uint16_t)lu != 0xffffu) {
                uint32_t g3 = GAME_VAR(uint32_t, Battle_State);
                uint32_t arg2c = (g3 >> 8) & 7u;
                CALL(Monster_DestroyAbsorbed, P, arg2c);
            }
        }

        g = GAME_VAR(uint32_t, Battle_State);
        arg2 = (g >> 11) & 7u;
        if (CALL(Place_HasMark, u13, arg2, 0x2dau) != 0) {
            uint32_t g2 = GAME_VAR(uint32_t, Battle_State);
            uint32_t arg2b = (g2 >> 11) & 7u;
            uint32_t lu = CALL(Place_FindAbsorbed, u13, arg2b);
            if ((uint16_t)lu != 0xffffu) {
                uint32_t g3 = GAME_VAR(uint32_t, Battle_State);
                uint32_t arg2c = (g3 >> 11) & 7u;
                CALL(Monster_DestroyAbsorbed, u13, arg2c);
            }
        }

        g = GAME_VAR(uint32_t, Battle_State);
        arg2 = (g >> 11) & 7u;
        if (CALL(Place_HasMark, u13, arg2, 0x5ffu) != 0 && b16 != 0u) {
            uint32_t id1 = CALL(Card_FromKind, 0x5ffu);
            CALL(Event_ShowCard, u13, id1);
            uint32_t id2 = CALL(Card_FromKind, 0x5ffu) & 0xffffu;
            uint32_t g2 = GAME_VAR(uint32_t, Battle_State);
            uint32_t a2b = (g2 >> 8) & 7u;
            CALL(Place_Destroy, P, a2b, 1u, id2);
        }

        g = GAME_VAR(uint32_t, Battle_State);
        arg2 = (g >> 11) & 7u;
        if (CALL(Place_HasMark, u13, arg2, 0x199u) != 0 && b17 != 0u) {
            uint32_t c1 = Read16_5a31a0(0xa57846u + p16);
            uint32_t g2 = GAME_VAR(uint32_t, Battle_State);
            uint32_t a3 = (g2 >> 8) & 7u;
            CALL(Event_ShowEffect, P, c1, a3);

            uint32_t c1b = Read16_5a31a0(0xa57846u + p16);
            uint32_t g3 = GAME_VAR(uint32_t, Battle_State);
            uint32_t a2b = (g3 >> 11) & 7u;
            CALL(Place_Destroy, u13, a2b, 1u, c1b);
        }

        CALL(Trigger_Release);
    } else {
        if (b1 != 0u) {
            uint32_t c1 = Read16_5a31a0(0xa57846u + p16);
            uint32_t r = CALL(Card_IsProhibited, c1, w1 >> 8);
            if (r == 0) {
                uint32_t c1a = Read16_5a31a0(0xa57846u + p16);
                uint32_t id = CALL(Card_Kind, c1a) & 0xffffu;
                if (id >= 0x4e6u && id <= 0x4e8u && b17 != 0u) {
                    uint32_t g = GAME_VAR(uint32_t, Battle_State);
                    uint32_t c1b = Read16_5a31a0(0xa57846u + p16);
                    uint32_t a3 = (g >> 8) & 7u;
                    CALL(Event_ShowEffect, P, c1b, a3);

                    uint32_t g2 = GAME_VAR(uint32_t, Battle_State);
                    uint32_t c1c = Read16_5a31a0(0xa57846u + p16);
                    uint32_t ev3 = (((g2 >> 11) & 7u) << 8) | u13;
                    CALL(Event_AddLink, P, c1c, ev3, 0xbu);
                }
            }

            uint32_t w2cur = Read16_5a31a0(ptr2);
            uint32_t c2cur = Read16_5a31a0(ptr2 + 2u);
            uint32_t r2 = CALL(Card_IsProhibited, c2cur, w2cur >> 8);
            if (r2 == 0) {
                uint32_t c2a = Read16_5a31a0(ptr2 + 2u);
                uint32_t id = CALL(Card_Kind, c2a) & 0xffffu;

                if (id == 0x2f9u) {
                    if (b17 != 0u) {
                        uint32_t g = GAME_VAR(uint32_t, Battle_State);
                        uint32_t c2b = Read16_5a31a0(ptr2 + 2u);
                        uint32_t ev3 = (((g >> 11) & 7u) << 8) | u13;
                        CALL(Event_AddLink, u13, c2b, ev3, 3u);
                    }
                } else if (id == 0x52fu) {
                    if (b17 != 0u) {
                        uint32_t c1check = Read16_5a31a0(0xa57846u + p16);
                        if (CALL(Card_IsMonster, c1check) != 0) {
                            uint32_t hi = Read8_5a31a0(0xa57845u + p16);
                            uint32_t lowcl = ((u13 << 4) | 0xbu) & 0xffu;
                            uint32_t constructed = (hi << 8) | lowcl;
                            uint32_t g = GAME_VAR(uint32_t, Battle_State);
                            uint32_t ev3 = (((g >> 11) & 7u) << 8) | u13;
                            uint32_t idret = CALL(Card_FromKind, 0x52fu);
                            CALL(Event_AddLink, u13, idret, ev3, constructed);
                        }
                    }
                } else if (id == 0x53cu) {
                    uint32_t sv = Read32_5a31a0(pp1_addr);
                    uint32_t constructed =
                        (((((sv >> 24) & 0x7fu) * 2u) + ((sv >> 12) & 1u)) << 8) | 3u;
                    uint32_t idret = CALL(Card_FromKind, 0x53cu);
                    CALL(Player_AddMark, u13, idret, constructed);
                }
            }
        }

        if (b2 != 0u) {
            uint32_t w2cur = Read16_5a31a0(ptr2);
            uint32_t c2cur = Read16_5a31a0(ptr2 + 2u);
            uint32_t r = CALL(Card_IsProhibited, c2cur, w2cur >> 8);
            if (r == 0) {
                uint32_t c2a = Read16_5a31a0(ptr2 + 2u);
                uint32_t id = CALL(Card_Kind, c2a) & 0xffffu;
                if (id >= 0x4e6u && id <= 0x4e8u && b16 != 0u) {
                    uint32_t g = GAME_VAR(uint32_t, Battle_State);
                    uint32_t c2b = Read16_5a31a0(ptr2 + 2u);
                    uint32_t a3 = (g >> 11) & 7u;
                    CALL(Event_ShowEffect, u13, c2b, a3);

                    uint32_t g2 = GAME_VAR(uint32_t, Battle_State);
                    uint32_t c2c = Read16_5a31a0(ptr2 + 2u);
                    uint32_t ev3 = (((g2 >> 8) & 7u) << 8) | (P & 0xffu);
                    CALL(Event_AddLink, u13, c2c, ev3, 0xbu);
                }
            }

            uint32_t w1cur = Read16_5a31a0(Battle_Fighters + p16);
            uint32_t c1cur = Read16_5a31a0(0xa57846u + p16);
            uint32_t r2 = CALL(Card_IsProhibited, c1cur, w1cur >> 8);
            if (r2 == 0) {
                uint32_t c1a = Read16_5a31a0(0xa57846u + p16);
                uint32_t id = CALL(Card_Kind, c1a) & 0xffffu;

                if (id == 0x53cu) {
                    uint32_t sv = Read32_5a31a0(pp2_addr);
                    uint32_t constructed =
                        (((((sv >> 24) & 0x7fu) * 2u) + ((sv >> 12) & 1u)) << 8) | 3u;
                    uint32_t idret = CALL(Card_FromKind, 0x53cu);
                    CALL(Player_AddMark, P, idret, constructed);
                } else if (id == 0x52fu) {
                    if (b16 != 0u) {
                        uint32_t c2check = Read16_5a31a0(ptr2 + 2u);
                        if (CALL(Card_IsMonster, c2check) != 0) {
                            uint32_t hi = Read8_5a31a0(ptr2 + 1u);
                            uint32_t p_low = P & 0xffu;
                            uint32_t lowcl = ((p_low << 4) | 0xbu) & 0xffu;
                            uint32_t constructed = (hi << 8) | lowcl;
                            uint32_t g = GAME_VAR(uint32_t, Battle_State);
                            uint32_t ev3 = (((g >> 8) & 7u) << 8) | p_low;
                            uint32_t idret = CALL(Card_FromKind, 0x52fu);
                            CALL(Event_AddLink, P, idret, ev3, constructed);
                        }
                    }
                } else if (id == 0x2f9u) {
                    if (b16 != 0u) {
                        uint32_t g = GAME_VAR(uint32_t, Battle_State);
                        uint32_t c1z = Read16_5a31a0(0xa57846u + p16);
                        uint32_t ev3 = (((g >> 8) & 7u) << 8) | (P & 0xffu);
                        CALL(Event_AddLink, P, c1z, ev3, 3u);
                    }
                }
            }
        }
    }

    uint32_t old = GAME_VAR(uint32_t, Duel_PhaseStep);
    uint32_t delta = ((old + 1u) & 0xffu) ^ (old & 0xffu);
    uint16_t oldw = GAME_VAR(uint16_t, Duel_PhaseStep);
    GAME_VAR(uint16_t, Duel_PhaseStep) = (uint16_t)(oldw ^ (uint16_t)delta);

    return 0u;
}
