#include "../decomp.h"

static void AdvanceState_5a3af0(void)
{
    uint32_t s = (uint32_t)GAME_VAR(uint8_t, Duel_PhaseStep);
    uint16_t t = (uint16_t)((((s + 1u) & 0xffu) ^ s) & 0xffu);
    GAME_VAR(uint16_t, Duel_PhaseStep) ^= t;
}

/* closes the battle phase */
GAME_FN(0x5a3af0, CDECLCALL, uint32_t, BattleStep_End, (uint32_t arg))
{
    uint32_t state = (uint32_t)GAME_VAR(uint8_t, Duel_PhaseStep);

    switch (state) {
    case 0: {
        uint32_t side = (uint32_t)GAME_VAR(uint8_t, Duel_Phase) & 1u;
        CALL(Trigger_Post, side, 0x16u, 0u);
        AdvanceState_5a3af0();
        return 0;
    }

    case 1: {
        for (int outer = 0; outer < 2; ++outer) {
            uint32_t side = ((uint32_t)GAME_VAR(uint8_t, Duel_Phase) & 1u) ^ (uint32_t)outer;

            for (int j = 0; j < 5; ++j) {
                uint32_t off = (side & 1u) * 0xd44u + (uint32_t)j * 0x90u;
                uint32_t cardid = (uint32_t)GAME_VAR(uint16_t, Place_Card + off) & 0xfffu;

                if (CALL(Place_HasActive, side, (uint32_t)j, 0x540u) != 0) {
                    uint16_t flags = GAME_VAR(uint16_t, Place_Flags + off);
                    if ((flags & 0x200u) == 0 && (flags & 1u) == 0) {
                        uint32_t packed = (((uint32_t)j & 0xffu) << 8) | (side & 0xffu);
                        CALL(Event_ShowEffect, side, cardid, (uint32_t)j);
                        CALL(Monster_SwitchPositionBy, side, (uint32_t)j, 0u, 0u, 0u);
                        CALL(Place_PostMarkDrop, side, (uint32_t)j, 0x540u, 1u);
                        CALL(Event_AddLink, side, cardid, packed, 0x2cu);
                    }
                }
            }
        }
        AdvanceState_5a3af0();
        return 0;
    }

    case 2: {
        for (int outer = 0; outer < 2; ++outer) {
            uint32_t side = ((uint32_t)GAME_VAR(uint8_t, Duel_Phase) & 1u) ^ (uint32_t)outer;

            for (int j = 0; j < 5; ++j) {
                if (CALL(Place_HasMark, side, (uint32_t)j, 0x49eu) != 0) {
                    uint32_t v7 = CALL(Card_FromKind, 0x49eu);
                    CALL(Event_ShowCard, side, v7);
                    uint32_t v4 = CALL(Card_FromKind, 0x49eu);
                    CALL(Place_Destroy, side, (uint32_t)j, 1u, v4 & 0xffffu);
                }
            }
        }
        AdvanceState_5a3af0();
        return 0;
    }

    case 3: {
        for (int outer = 0; outer < 2; ++outer) {
            uint32_t side = (uint32_t)outer & 1u;

            for (int j = 0; j < 5; ++j) {
                uint32_t off = (side & 1u) * 0xd44u + (uint32_t)j * 0x90u;
                uint32_t cardid = (uint32_t)GAME_VAR(uint16_t, Place_Card + off) & 0xfffu;

                if ((CALL(Card_Kind, cardid) & 0xffffu) == 0x52fu) {
                    if ((GAME_VAR(uint8_t, Place_Flags + off) & 2u) != 0) {
                        int32_t slot = (int32_t)CALL(Place_FindMark, (uint32_t)outer, (uint32_t)j, 0x52fu);

                        if (slot >= 0) {
                            uint32_t idx = side * 0x6a2u + (uint32_t)j * 0x48u + (uint32_t)slot;
                            uint16_t w = GAME_VAR(uint16_t, Place_LinkKind + idx * 2u);
                            uint32_t var6 = ((uint32_t)w >> 4) & 0xfu;
                            uint32_t var2 = ((uint32_t)w >> 8) & 0xffu;

                            int32_t a = (int32_t)CALL(Field_FindFreeSpellZone, var6);
                            uint32_t b = CALL(Card_FindLocation, var2);

                            if (a >= 0 && ((b >> 8) & 0xffu) == 0x0eu) {
                                uint32_t packed2 = (((uint32_t)a & 0xffu) << 8) | var6;
                                uint32_t packed3 = (((uint32_t)j & 0xffu) << 8) | ((uint32_t)outer & 0xffu);

                                CALL(Event_ShowEffect, (uint32_t)outer, cardid, (uint32_t)j);
                                CALL(Event_PutOnField, b & 0xffu, 0x0eu, var2, var6, (uint32_t)a, 1u, 0u);
                                CALL(Place_LinkCard, var6, packed2, packed3, 4u);
                                CALL(Place_PostMarkDrop, (uint32_t)outer, (uint32_t)j, 0x52fu, 0u);
                                return 0;
                            }
                        }
                    }
                }
            }
        }
        AdvanceState_5a3af0();
        return 0;
    }

    case 4: {
        for (int i = 0; i < 2; ++i) {
            if (CALL(Player_HasMark, (uint32_t)i, 0x53cu) != 0) {
                uint32_t id = CALL(Card_FromKind, 0x53cu);
                uint32_t packed = (id & 0xffffu) | ((uint32_t)i << 31) | 0x005f0000u;
                uint32_t r = CALL(Effect_Queue, packed, 0u, 0u);

                if (r != 0)
                    return 0;

                CALL(Player_DropMark, (uint32_t)i, 0x53cu, 0u);
                return 0;
            }
        }
        AdvanceState_5a3af0();
        return 0;
    }

    case 5: {
        for (int outer = 0; outer < 2; ++outer) {
            uint32_t side = ((uint32_t)GAME_VAR(uint8_t, Duel_Phase) & 1u) ^ (uint32_t)outer;

            for (int j = 0; j < 5; ++j) {
                uint32_t off = (side & 1u) * 0xd44u + (uint32_t)j * 0x90u;
                if ((GAME_VAR(uint32_t, Place_Card + off) & 0xfffu) != 0) {
                    CALL(Place_PostMarkDrop, side, (uint32_t)j, 0x3deu, 1u);
                }
            }
        }
        AdvanceState_5a3af0();
        return 0;
    }

    case 6: {
        uint32_t mask = 0;

        for (int outer = 0; outer < 2; ++outer) {
            uint32_t side = ((uint32_t)GAME_VAR(uint8_t, Duel_Phase) & 1u) ^ (uint32_t)outer;

            for (int j = 0; j < 5; ++j) {
                uint32_t off = (side & 1u) * 0xd44u + (uint32_t)j * 0x90u;

                if ((GAME_VAR(uint32_t, Place_Card + off) & 0xfffu) != 0 &&
                    CALL(Place_HasMark, side, (uint32_t)j, 0x3b1u) != 0) {
                    uint32_t shift = ((side << 4) + (uint32_t)j) & 31u;
                    mask |= 1u << shift;
                }
            }
        }

        CALL(Field_Destroy, 1u - arg, 0u, mask);
        AdvanceState_5a3af0();
        return 0;
    }

    default: {
        uint32_t a = arg;
        CALL(Player_DropMark, a, 0x602u, 1u);

        if (CALL(Player_HasMark, a, 0x246u) != 0) {
            CALL(Player_DropMark, a, 0x246u, 1u);
            GAME_VAR(uint16_t, Duel_Phase) =
                (uint16_t)(GAME_VAR(uint16_t, Duel_Phase) & 0x00ffu);
            GAME_VAR(uint16_t, Duel_PhaseStep) =
                (uint16_t)(GAME_VAR(uint16_t, Duel_PhaseStep) & 0xff00u);
            return 0;
        }

        return 1;
    }
    }
}
