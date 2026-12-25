#include "../decomp.h"

static void ToggleState_5bb720(void) {
    uint16_t w = GAME_VAR(uint16_t, Chain_ResolveState);
    uint8_t b = (uint8_t)w;
    uint8_t m = (uint8_t)((((uint8_t)((w & 0xfffeu) + 2u)) ^ b) & 0xfeu);
    GAME_VAR(uint16_t, Chain_ResolveState) = (uint16_t)(w ^ (uint16_t)m);
}

static void SetStateC8_5bb720(void) {
    uint16_t w = GAME_VAR(uint16_t, Chain_ResolveState);
    GAME_VAR(uint16_t, Chain_ResolveState) = (uint16_t)((w & 0xffc9u) | 0xc8u);
}

static void EmitEvent_5bb720(uint32_t prev_eax, uint32_t block) {
    uint32_t field = *(uint16_t *)(uintptr_t)(block + 2u);
    uint32_t a1 = ((prev_eax & 0xffff0000u) | field) << 15;
    uint32_t a2 = (field >> 1) & 0x1fu;
    a1 |= 0xb1u;
    CALL(Event_Post, a1, a2, 1u, 0u);
}

static void RunCase66_5bb720(void) {
    GAME_VAR(uint8_t, 0xa55c95) = (uint8_t)(GAME_VAR(uint8_t, 0xa55c95) | 0x80u);
    uint32_t count = GAME_VAR(uint16_t, Chain_Length);
    for (uint32_t i = count; i != 0u; --i) {
        uint32_t block = Chain_Links + (i - 1u) * 0x14u;
        uint16_t field = *(uint16_t *)(uintptr_t)(block + 2u);
        if ((uint8_t)(field & 0x3eu) <= 0x14u) {
            uint32_t p = (uint32_t)(field & 1u);
            uint32_t idx = (uint32_t)((field >> 1) & 0x1fu);
            uint32_t off = p * 0xd44u + idx * 0x90u;
            if ((*(uint32_t *)(uintptr_t)(Place_Card + off) & 0xfffu) != 0u &&
                (*(uint8_t *)(uintptr_t)(Place_State + off) & 4u) != 0u) {
                CALL(Place_SendToGraveBy, block, p, idx);
            }
        }
    }
    ToggleState_5bb720();
}

GAME_FN(0x5bb720, THISCALL, uint32_t, Chain_Resolve, (uint32_t self)) {
    uint32_t idx = (uint32_t)GAME_VAR(uint16_t, Chain_Count);
    uint32_t esi = 0xa55b2cu + idx * 0x14u;
    uint32_t edi = (idx >= 2u) ? (0xa55b18u + idx * 0x14u) : 0u;
    uint32_t selector = (GAME_VAR(uint32_t, Chain_ResolveState) >> 1) & 0x7fu;

    switch (selector) {
    case 0: {
        GAME_VAR(uint16_t, Trigger_State) = (uint16_t)(GAME_VAR(uint16_t, Trigger_State) & 0x80ffu);
        GAME_VAR(uint16_t, Chain_AskState) = (uint16_t)(GAME_VAR(uint16_t, Chain_AskState) & 0xdfffu);
        if (idx < 2u) {
            uint16_t w = GAME_VAR(uint16_t, Chain_ResolveState);
            GAME_VAR(uint16_t, Chain_ResolveState) = (uint16_t)((w & 0xff09u) | 8u);
        } else {
            ToggleState_5bb720();
        }
        return 1u;
    }

    case 1:
        CALL(Chain_ShowLinks, 0xa55b40u, 1u);
        ToggleState_5bb720();
        return 1u;

    case 2: {
        uint32_t r = CALL(Windows_AreIdle);
        if (r != 0u) {
            ToggleState_5bb720();
        }
        return 1u;
    }

    case 3:
        ToggleState_5bb720();
        return 1u;

    case 4: {
        uint16_t card = *(uint16_t *)(uintptr_t)esi;
        uint32_t r1 = CALL(Card_IsMonster, (self & 0xffff0000u) | (uint32_t)card);

        if (r1 != 0u) {
            uint16_t card2 = *(uint16_t *)(uintptr_t)esi;
            uint32_t r2 = CALL(Card_HasFlipEffect, (uint32_t)card2, 0u);
            if (r2 != 0u) {
                uint32_t r3 = CALL(Field_CountActiveBoth, 0x5fau);
                if (r3 != 0u ||
                    (*(uint8_t *)(uintptr_t)(esi + 4u) & 4u) != 0u) {
                    EmitEvent_5bb720(r3, esi);
                    SetStateC8_5bb720();
                    return 1u;
                }
            }
        } else {
            uint16_t field = *(uint16_t *)(uintptr_t)(esi + 2u);
            if ((field & 0x3000u) != 0x2000u) {
                if ((*(uint8_t *)(uintptr_t)(esi + 4u) & 4u) != 0u) {
                    EmitEvent_5bb720(0u, esi);
                    *(uint16_t *)(uintptr_t)(esi + 4u) =
                        (uint16_t)(*(uint16_t *)(uintptr_t)(esi + 4u) | 4u);
                } else {
                    uint16_t card3 = *(uint16_t *)(uintptr_t)esi;
                    uint32_t r4 = CALL(Card_IsNegated,
                        (uint32_t)(field & 1u),
                        (uint32_t)((field >> 1) & 0x1fu),
                        (uint32_t)card3
                    );
                    if (r4 != 0u) {
                        EmitEvent_5bb720(r4, esi);
                        *(uint16_t *)(uintptr_t)(esi + 4u) =
                            (uint16_t)(*(uint16_t *)(uintptr_t)(esi + 4u) | 4u);
                    }
                }
            }
        }

        {
            uint16_t field = *(uint16_t *)(uintptr_t)(esi + 2u);
            if ((field & 0x3000u) != 0x2000u &&
                (*(uint8_t *)(uintptr_t)(esi + 4u) & 2u) != 0u) {
                uint32_t block = Chain_Links +
                    (uint32_t)GAME_VAR(uint16_t, Chain_Count) * 0x14u;
                CALL(Place_DestroyNegated,
                    block,
                    (uint32_t)(field & 1u),
                    (uint32_t)((field >> 1) & 0x1fu)
                );
                SetStateC8_5bb720();
            } else {
                GAME_VAR(uint16_t, Ask_RunStep) = 0x0080u;
                ToggleState_5bb720();
            }
        }
        return 1u;
    }

    case 5: {
        uint16_t card = *(uint16_t *)(uintptr_t)esi;
        int32_t ci = (int32_t)CALL(Effect_Find, (self & 0xffff0000u) | (uint32_t)card);
        if (ci < 0 ||
            *(uint32_t *)(uintptr_t)(Effect_RunFn + (uint32_t)ci * 24u) == 0u) {
            GAME_VAR(uint32_t, Pending_Questions) = GAME_VAR(uint32_t, Pending_Questions) | 0x100000u;
            {
                uint16_t w = GAME_VAR(uint16_t, Chain_ResolveState);
                GAME_VAR(uint16_t, Chain_ResolveState) = (uint16_t)((w & 0xff0fu) | 0x0eu);
            }
            return 1u;
        }

        if (CALL(Chain_IsTheirs, esi) != 0u) {
            uint8_t *frame = (uint8_t *)guest_frame();
            uint16_t g80 = GAME_VAR(uint16_t, Chain_Count);
            uint32_t len = 0x16u;

            *(uint16_t *)(frame + 0x14) = g80;
            CALL(MemCopy,
                (uint32_t)(uintptr_t)(frame + 0x16),
                esi,
                0x14u
            );
            if (GAME_VAR(uint16_t, Chain_Count) > 1u) {
                CALL(MemCopy,
                    (uint32_t)(uintptr_t)(frame + 0x2a),
                    edi,
                    0x14u
                );
                len = 0x2au;
            }
            CALL(Net_Send,
                0xf071u,
                (uint32_t)(uintptr_t)(frame + 0x14),
                len
            );
        }

        GAME_VAR(uint32_t, Pending_Questions) =
            GAME_VAR(uint32_t, Pending_Questions) & 0xffefffffu;
        ToggleState_5bb720();
        return 1u;
    }

    case 6: {
        if (CALL(Chain_IsTheirs, esi) != 0u) {
            ToggleState_5bb720();
            return 1u;
        }

        uint32_t r = CALL(Effect_Run, esi, edi);
        uint8_t old = GAME_VAR(uint8_t, Ask_RunStep);
        uint32_t v = ((r & 0xffu) ^ (uint32_t)old) & 0xffu;
        GAME_VAR(uint16_t, Ask_RunStep) =
            (uint16_t)(GAME_VAR(uint16_t, Ask_RunStep) ^ (uint16_t)v);
        if (GAME_VAR(uint8_t, Ask_RunStep) != 0u) {
            return 1u;
        }

        GAME_VAR(uint32_t, Pending_Questions) = GAME_VAR(uint32_t, Pending_Questions) | 0x100000u;
        ToggleState_5bb720();
        return 1u;
    }

    case 7: {
        if ((GAME_VAR(uint32_t, Pending_Questions) & 0x100000u) == 0u) {
            return 1u;
        }

        if (CALL(Chain_GoesToGrave, esi) != 0u) {
            uint16_t field = *(uint16_t *)(uintptr_t)(esi + 2u);
            CALL(Place_ChangeFlag,
                (uint32_t)(field & 1u),
                (uint32_t)((field >> 1) & 0x1fu),
                2u,
                1u
            );
        }

        {
            uint16_t flags = *(uint16_t *)(uintptr_t)(esi + 4u);
            if ((flags & 2u) != 0u) {
                SetStateC8_5bb720();
                return 1u;
            }

            uint16_t field = *(uint16_t *)(uintptr_t)(esi + 2u);
            if ((uint8_t)(field & 0x3eu) > 0x14u ||
                (field & 0x3000u) != 0u) {
                SetStateC8_5bb720();
                return 1u;
            }

            uint32_t r = CALL(Player_FindStolenCard,
                (uint32_t)(field & 1u),
                (uint32_t)((flags >> 5) & 0xffu)
            );
            if (r == 0u) {
                SetStateC8_5bb720();
                return 1u;
            }

            uint32_t cardId = CALL(Card_FromKind, 0x443u);
            CALL(Event_ShowCard,
                (uint32_t)(*(uint8_t *)(uintptr_t)(esi + 2u) & 1u),
                cardId
            );
            CALL(Player_TakeDamage,
                (uint32_t)(*(uint8_t *)(uintptr_t)(esi + 2u) & 1u),
                0x7d0u
            );
            SetStateC8_5bb720();
            return 1u;
        }
    }

    case 0x64: {
        uint16_t field = *(uint16_t *)(uintptr_t)(esi + 2u);
        if ((uint8_t)(field & 0x3eu) <= 0x14u) {
            uint32_t p = (uint32_t)(field & 1u);
            uint32_t idx2 = (uint32_t)((field >> 1) & 0x1fu);
            uint32_t off = p * 0xd44u + idx2 * 0x90u;
            if ((*(uint8_t *)(uintptr_t)(Place_State + off) & 2u) != 0u) {
                CALL(Place_ChangeFlag, p, idx2, 1u, 0u);
                return 1u;
            }
        }

        if (CALL(Field_Settle) == 0u) {
            ToggleState_5bb720();
        }
        return 1u;
    }

    case 0x65: {
        CALL(Duel_CheckWin);
        {
            uint16_t n = (uint16_t)(GAME_VAR(uint16_t, Chain_Count) - 1u);
            GAME_VAR(uint16_t, Chain_Count) = n;
            if (n != 0u) {
                uint32_t st = GAME_VAR(uint32_t, Chain_ResolveState);
                GAME_VAR(uint16_t, Trigger_State) =
                    (uint16_t)(GAME_VAR(uint16_t, Trigger_State) & 0x80ffu);
                GAME_VAR(uint16_t, Chain_AskState) =
                    (uint16_t)(GAME_VAR(uint16_t, Chain_AskState) & 0xdfffu);
                GAME_VAR(uint16_t, Chain_ResolveState) =
                    (uint16_t)((st & 0xff03u) | 2u);
                return 1u;
            }
        }

        ToggleState_5bb720();
        RunCase66_5bb720();
        return 1u;
    }

    case 0x66:
        RunCase66_5bb720();
        return 1u;

    case 0x67:
        if (CALL(Field_Settle) == 0u) {
            GAME_VAR(uint16_t, Trigger_State) =
                (uint16_t)(GAME_VAR(uint16_t, Trigger_State) & 0x7fffu);
            ToggleState_5bb720();
        }
        return 1u;

    default:
        GAME_VAR(uint16_t, Chain_ResolveState) =
            (uint16_t)(GAME_VAR(uint16_t, Chain_ResolveState) & 0xfffeu);
        return 1u;
    }
}
