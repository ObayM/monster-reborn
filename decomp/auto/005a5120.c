#include "../decomp.h"

static uint16_t inc_state_word(uint16_t v) {
    return (uint16_t)((((uint32_t)(v & 0xff00u) + 0x100u) ^ (uint32_t)(v & 0x00ffu)));
}

static uint16_t inc_index_word(uint16_t v) {
    uint32_t x = (((uint32_t)(v & 0xff00u) + 0x100u) ^ (uint32_t)v) & 0x7f00u;
    return (uint16_t)((uint32_t)v ^ x);
}

GAME_FN(0x5a5120, CDECLCALL, uint32_t, EndPhase_Run, (void)) {
    uint32_t side = (uint32_t)(GAME_VAR(uint8_t, Duel_Phase) & 1u);
    uint32_t state = ((uint32_t)GAME_VAR(uint16_t, Duel_TurnStep)) >> 8;
    uint32_t flag23 = (FIELD(uint32_t, (void *)Player_State, side * 0xd44u) >> 23) & 1u;

    switch (state) {
    case 0:
        if (flag23 == 0u) {
            CALL(Event_Post, (side ? 0x8000u : 0u) | 0x55u, 0u, 0u, 0u);
            CALL(Trigger_Post, (uint32_t)(GAME_VAR(uint8_t, Duel_Phase) & 1u), 3u, 0u);
        }
        GAME_VAR(uint16_t, Duel_ListState) =
            (uint16_t)(GAME_VAR(uint16_t, Duel_ListState) & 0x8000u);
        GAME_VAR(uint16_t, Duel_TurnStep) =
            (uint16_t)((GAME_VAR(uint16_t, Duel_TurnStep) & 0x00ffu) | 0x0200u);
        return 0u;

    case 2:
        if (CALL(EndPhase_FangOfCritias, side) == 0u) {
            return 0u;
        }
        {
            uint16_t sw = GAME_VAR(uint16_t, Duel_TurnStep);
            uint16_t ow = GAME_VAR(uint16_t, Duel_ListState);
            uint16_t ns = inc_state_word(sw);
            uint16_t nw = (uint16_t)((ow & 0x85ffu) | 0x0500u);
            GAME_VAR(uint16_t, Duel_TurnStep) = ns;
            GAME_VAR(uint16_t, Duel_ListState) = nw;
        }
        goto L_case3;

    case 3:
    L_case3:
        for (;;) {
            uint16_t cur = GAME_VAR(uint16_t, Duel_ListState);
            if ((cur & 0x7f00u) >= 0x0a00u) {
                break;
            }
            {
                uint32_t idx = ((uint32_t)cur >> 8) & 0x7fu;
                uint32_t off = side * 0xd44u + idx * 0x90u;

                if ((FIELD(uint32_t, (void *)Place_Card, off) & 0x0fffu) != 0u &&
                    (FIELD(uint8_t, (void *)Place_Flags, off) & 2u) != 0u) {
                    uint32_t id = CALL(Card_Kind,
                        FIELD(uint32_t, (void *)Place_Card, off) & 0x0fffu
                    );
                    if ((uint16_t)id == 0x0047u) {
                        if ((FIELD(uint8_t, (void *)Place_State, off) & 0x20u) == 0u) {
                            uint32_t flags = GAME_VAR(uint32_t, Duel_Flags);
                            if ((flags & 0x10000u) == 0u && (flags & 0x10u) == 0u) {
                                CALL(Event_Post,
                                    (side ? 0x8000u : 0u) | 0x8bu,
                                    idx, 1u, 0u
                                );
                                GAME_VAR(uint16_t, Duel_ListState) =
                                    inc_index_word(GAME_VAR(uint16_t, Duel_ListState));
                                return 0u;
                            }
                        }
                    }
                }

                GAME_VAR(uint16_t, Duel_ListState) =
                    inc_index_word(GAME_VAR(uint16_t, Duel_ListState));
            }
        }
        {
            uint16_t sw = GAME_VAR(uint16_t, Duel_TurnStep);
            uint16_t ow = GAME_VAR(uint16_t, Duel_ListState);
            uint16_t ns = inc_state_word(sw);
            uint16_t nw = (uint16_t)((ow & 0x85ffu) | 0x0500u);
            GAME_VAR(uint16_t, Duel_TurnStep) = ns;
            GAME_VAR(uint16_t, Duel_ListState) = nw;
        }
        goto L_case4;

    case 4:
    L_case4:
        for (;;) {
            uint16_t cur = GAME_VAR(uint16_t, Duel_ListState);
            if ((cur & 0x7f00u) >= 0x0a00u) {
                break;
            }
            {
                uint32_t idx = ((uint32_t)cur >> 8) & 0x7fu;
                uint32_t other = 1u - side;
                uint32_t off = other * 0xd44u + idx * 0x90u;

                if ((FIELD(uint32_t, (void *)Place_Card, off) & 0x0fffu) != 0u &&
                    (FIELD(uint8_t, (void *)Place_Flags, off) & 2u) != 0u) {
                    uint32_t id = CALL(Card_Kind,
                        FIELD(uint32_t, (void *)Place_Card, off) & 0x0fffu
                    );
                    uint16_t id16 = (uint16_t)id;

                    if (id16 == 0x015bu) {
                        CALL(Event_Post,
                            (other ? 0x8000u : 0u) | 0x8bu,
                            idx, 1u, 0u
                        );
                        if (flag23 == 0u &&
                            (FIELD(uint8_t, (void *)Place_Flags, off) & 0x3cu) == 0x08u) {
                            CALL(Place_Destroy, other, idx, 0u, 0u);
                        }
                        GAME_VAR(uint16_t, Duel_ListState) =
                            inc_index_word(GAME_VAR(uint16_t, Duel_ListState));
                        return 0u;
                    }

                    if (id16 == 0x04ceu) {
                        CALL(Event_Post,
                            (other ? 0x8000u : 0u) | 0x8bu,
                            idx, 1u, 0u
                        );
                        if (flag23 == 0u &&
                            (FIELD(uint8_t, (void *)Place_Flags, off) & 0x3cu) == 0x04u) {
                            CALL(Place_Destroy, other, idx, 0u, 0u);
                        }
                        GAME_VAR(uint16_t, Duel_ListState) =
                            inc_index_word(GAME_VAR(uint16_t, Duel_ListState));
                        return 0u;
                    }
                }

                GAME_VAR(uint16_t, Duel_ListState) =
                    inc_index_word(GAME_VAR(uint16_t, Duel_ListState));
            }
        }
        GAME_VAR(uint16_t, Duel_TurnStep) =
            inc_state_word(GAME_VAR(uint16_t, Duel_TurnStep));
        return 0u;

    case 5:
        for (uint32_t outer = 0u; outer < 2u; ++outer) {
            uint32_t u = outer ^ side;
            uint32_t baseOff = (u & 1u) * 0xd44u;

            for (uint32_t k = 0u; k < 5u; ++k) {
                uint32_t j = 5u + k;
                uint32_t off = baseOff + k * 0x90u;
                uint32_t ci = CALL(Card_FromKind, 0x60cu);
                uint32_t cw = FIELD(uint32_t, (void *)SpellPlace_Card, off);

                if ((uint16_t)(cw & 0x0fffu) == (uint16_t)ci &&
                    (FIELD(uint8_t, (void *)SpellPlace_Card, off + 6u) & 2u) != 0u) {
                    uint32_t res = CALL(Place_AttachedTo, u, j);
                    uint32_t low = res & 0xffu;

                    if (low == side) {
                        CALL(Event_Post,
                            (u ? 0x8000u : 0u) | 0x8bu,
                            j, 1u, 0u
                        );

                        if (flag23 == 0u &&
                            (FIELD(uint8_t, (void *)SpellPlace_Card, off + 0x8cu) & 0x20u) == 0u &&
                            (FIELD(uint8_t, (void *)SpellPlace_Card, off + 6u) & 0x3cu) == 0x04u) {
                            uint32_t cardId =
                                FIELD(uint32_t, (void *)SpellPlace_Card, off) & 0x0fffu;

                            CALL(Event_ShowEffect, u, cardId, j);
                            FIELD(uint32_t, (void *)SpellPlace_Card, off) =
                                FIELD(uint32_t, (void *)SpellPlace_Card, off) & 0xfffff000u;

                            {
                                uint32_t ci2 = CALL(Card_FromKind, 0x60cu);
                                uint32_t arg2 = (res >> 8) & 0xffu;
                                uint32_t arg3 = (u != low) ? 1u : 0u;
                                uint32_t arg4 = ci2 & 0xffffu;
                                uint32_t handled =
                                    CALL(Place_Destroy, low, arg2, arg3, arg4);
                                uint32_t ci3 = CALL(Card_FromKind, 0x60cu);
                                uint32_t oldCard =
                                    FIELD(uint32_t, (void *)SpellPlace_Card, off);

                                FIELD(uint32_t, (void *)SpellPlace_Card, off) =
                                    (oldCard & 0xfffff000u) | (ci3 & 0x0fffu);

                                if (handled != 0u) {
                                    CALL(Place_ReturnToHand, u, j, 0u, 0u);
                                }
                            }
                        }
                    }
                }
            }
        }
        GAME_VAR(uint16_t, Duel_TurnStep) =
            inc_state_word(GAME_VAR(uint16_t, Duel_TurnStep));
        return 0u;

    case 6:
        for (uint32_t outer = 0u; outer < 2u; ++outer) {
            uint32_t u = outer ^ side;
            uint32_t baseOff = (u & 1u) * 0xd44u;

            for (uint32_t idx = 0u; idx < 5u; ++idx) {
                uint32_t off = baseOff + idx * 0x90u;

                if ((FIELD(uint16_t, (void *)Place_Card, off) & 0x0fffu) != 0u) {
                    uint32_t rc = CALL(Monster_IgnoresSpells, u, idx);
                    uint32_t bVar = 0u;
                    uint32_t uStack = 0u;

                    if (u == side) {
                        uint32_t count =
                            ((uint32_t)FIELD(uint16_t, (void *)Place_Flags, off) >> 6) & 7u;

                        if (count != 0u) {
                            CALL(Event_Post,
                                (u ? 0x8000u : 0u) | 0x97u,
                                idx, count - 1u, 0u
                            );
                            if (flag23 == 0u && count - 1u == 0u) {
                                bVar = 1u;
                                uStack = 1u;
                            }
                        }
                    }

                    {
                        uint32_t r458 = CALL(Place_HasMark, u, idx, 0x458u);
                        if (r458 != 0u) {
                            bVar = 1u;
                        }
                    }

                    if (rc == 0u) {
                        uint32_t r8000 = CALL(Place_HasMarkTag, u, idx, 0x8000u);
                        if (r8000 != 0u) {
                            bVar = 1u;
                        }
                    }

                    {
                        uint32_t r5e8 = CALL(Place_HasMark, u, idx, 0x5e8u);
                        if (r5e8 != 0u || bVar != 0u) {
                            CALL(Place_Destroy, u, idx, uStack, 0u);
                        }
                    }
                }
            }
        }
        GAME_VAR(uint16_t, Duel_TurnStep) =
            inc_state_word(GAME_VAR(uint16_t, Duel_TurnStep));
        return 0u;

    case 7:
        if (flag23 != 0u) {
            return 1u;
        }
        {
            uint16_t sw = GAME_VAR(uint16_t, Duel_TurnStep);
            GAME_VAR(uint16_t, Duel_TurnStep) =
                (uint16_t)((sw & 0x00ffu) | 0x0a00u);
        }
        goto L_case10;

    case 10:
    L_case10:
        {
            uint16_t sw = GAME_VAR(uint16_t, Duel_TurnStep);
            uint16_t ns = inc_state_word(sw);
            GAME_VAR(uint16_t, Duel_ListState) =
                (uint16_t)(GAME_VAR(uint16_t, Duel_ListState) & 0x8000u);
            GAME_VAR(uint16_t, Duel_TurnStep) = ns;
        }
        goto L_case11;

    case 11:
    L_case11:
        for (;;) {
            uint32_t idx = (uint32_t)GAME_VAR(uint16_t, Duel_ListState) & 0xffu;

            if (idx >= 10u) {
                uint16_t sw = GAME_VAR(uint16_t, Duel_TurnStep);
                GAME_VAR(uint16_t, Duel_TurnStep) =
                    (uint16_t)((sw & 0x00ffu) | 0x6400u);
                return 0u;
            }

            {
                uint32_t fn = FIELD(uint32_t, (void *)EndPhase_List, idx * 4u);
                uint32_t done = CALL_CDECL(fn, side);

                if (done == 0u) {
                    return 0u;
                }
            }

            GAME_VAR(uint16_t, Duel_ListState) =
                (uint16_t)(GAME_VAR(uint16_t, Duel_ListState) & 0x80ffu);
            {
                uint32_t low = (uint32_t)(GAME_VAR(uint16_t, Duel_ListState) & 0x00ffu);
                uint32_t delta = ((low + 1u) & 0xffu) ^ low;
                GAME_VAR(uint16_t, Duel_ListState) =
                    (uint16_t)(GAME_VAR(uint16_t, Duel_ListState) ^ (uint16_t)delta);
            }
        }

    case 100:
        {
            uint32_t r = CALL(Field_CountActiveBoth, 0x593u);

            if (r != 0u) {
                GAME_VAR(uint16_t, Duel_TurnStep) =
                    inc_state_word(GAME_VAR(uint16_t, Duel_TurnStep));
                return 0u;
            }

            {
                uint32_t v =
                    (uint32_t)FIELD(uint8_t, (void *)Player_HandCount, side * 0xd44u);

                if (v <= 6u) {
                    GAME_VAR(uint16_t, Duel_TurnStep) =
                        inc_state_word(GAME_VAR(uint16_t, Duel_TurnStep));
                    return 0u;
                }

                CALL(Question_Discard, side, v - 6u, 0u, 0u);
                return 0u;
            }
        }

    default:
        return 1u;
    }
}
