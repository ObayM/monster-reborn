#include "../decomp.h"

static uint16_t inc_state_word(uint16_t v) {
    return (uint16_t)((((uint32_t)(v & 0xff00u) + 0x100u) ^ (uint32_t)(v & 0x00ffu)));
}

static uint16_t inc_index_word(uint16_t v) {
    uint32_t x = (((uint32_t)(v & 0xff00u) + 0x100u) ^ (uint32_t)v) & 0x7f00u;
    return (uint16_t)((uint32_t)v ^ x);
}

/* Advances one phase of the card-battle state machine. */
GAME_FN(0x5a5120, CDECLCALL, uint32_t, sub_5a5120, (void)) {
    uint32_t side = (uint32_t)(GAME_VAR(uint8_t, 0xa577fa) & 1u);
    uint32_t state = ((uint32_t)GAME_VAR(uint16_t, 0xa577fe)) >> 8;
    uint32_t flag23 = (FIELD(uint32_t, (void *)0xa56430, side * 0xd44u) >> 23) & 1u;

    switch (state) {
    case 0:
        if (flag23 == 0u) {
            CALL_CDECL(0x5b9170u, (side ? 0x8000u : 0u) | 0x55u, 0u, 0u, 0u);
            CALL_CDECL(0x598590u, (uint32_t)(GAME_VAR(uint8_t, 0xa577fa) & 1u), 3u, 0u);
        }
        GAME_VAR(uint16_t, 0xa57800) =
            (uint16_t)(GAME_VAR(uint16_t, 0xa57800) & 0x8000u);
        GAME_VAR(uint16_t, 0xa577fe) =
            (uint16_t)((GAME_VAR(uint16_t, 0xa577fe) & 0x00ffu) | 0x0200u);
        return 0u;

    case 2:
        if (CALL_CDECL(0x5a46b0u, side) == 0u) {
            return 0u;
        }
        {
            uint16_t sw = GAME_VAR(uint16_t, 0xa577fe);
            uint16_t ow = GAME_VAR(uint16_t, 0xa57800);
            uint16_t ns = inc_state_word(sw);
            uint16_t nw = (uint16_t)((ow & 0x85ffu) | 0x0500u);
            GAME_VAR(uint16_t, 0xa577fe) = ns;
            GAME_VAR(uint16_t, 0xa57800) = nw;
        }
        goto L_case3;

    case 3:
    L_case3:
        for (;;) {
            uint16_t cur = GAME_VAR(uint16_t, 0xa57800);
            if ((cur & 0x7f00u) >= 0x0a00u) {
                break;
            }
            {
                uint32_t idx = ((uint32_t)cur >> 8) & 0x7fu;
                uint32_t off = side * 0xd44u + idx * 0x90u;

                if ((FIELD(uint32_t, (void *)0xa55d74, off) & 0x0fffu) != 0u &&
                    (FIELD(uint8_t, (void *)0xa55d7a, off) & 2u) != 0u) {
                    uint32_t id = CALL_CDECL(
                        0x4022e0u,
                        FIELD(uint32_t, (void *)0xa55d74, off) & 0x0fffu
                    );
                    if ((uint16_t)id == 0x0047u) {
                        if ((FIELD(uint8_t, (void *)0xa55e00, off) & 0x20u) == 0u) {
                            uint32_t flags = GAME_VAR(uint32_t, 0xa577ec);
                            if ((flags & 0x10000u) == 0u && (flags & 0x10u) == 0u) {
                                CALL_CDECL(
                                    0x5b9170u,
                                    (side ? 0x8000u : 0u) | 0x8bu,
                                    idx, 1u, 0u
                                );
                                GAME_VAR(uint16_t, 0xa57800) =
                                    inc_index_word(GAME_VAR(uint16_t, 0xa57800));
                                return 0u;
                            }
                        }
                    }
                }

                GAME_VAR(uint16_t, 0xa57800) =
                    inc_index_word(GAME_VAR(uint16_t, 0xa57800));
            }
        }
        {
            uint16_t sw = GAME_VAR(uint16_t, 0xa577fe);
            uint16_t ow = GAME_VAR(uint16_t, 0xa57800);
            uint16_t ns = inc_state_word(sw);
            uint16_t nw = (uint16_t)((ow & 0x85ffu) | 0x0500u);
            GAME_VAR(uint16_t, 0xa577fe) = ns;
            GAME_VAR(uint16_t, 0xa57800) = nw;
        }
        goto L_case4;

    case 4:
    L_case4:
        for (;;) {
            uint16_t cur = GAME_VAR(uint16_t, 0xa57800);
            if ((cur & 0x7f00u) >= 0x0a00u) {
                break;
            }
            {
                uint32_t idx = ((uint32_t)cur >> 8) & 0x7fu;
                uint32_t other = 1u - side;
                uint32_t off = other * 0xd44u + idx * 0x90u;

                if ((FIELD(uint32_t, (void *)0xa55d74, off) & 0x0fffu) != 0u &&
                    (FIELD(uint8_t, (void *)0xa55d7a, off) & 2u) != 0u) {
                    uint32_t id = CALL_CDECL(
                        0x4022e0u,
                        FIELD(uint32_t, (void *)0xa55d74, off) & 0x0fffu
                    );
                    uint16_t id16 = (uint16_t)id;

                    if (id16 == 0x015bu) {
                        CALL_CDECL(
                            0x5b9170u,
                            (other ? 0x8000u : 0u) | 0x8bu,
                            idx, 1u, 0u
                        );
                        if (flag23 == 0u &&
                            (FIELD(uint8_t, (void *)0xa55d7a, off) & 0x3cu) == 0x08u) {
                            CALL_CDECL(0x577840u, other, idx, 0u, 0u);
                        }
                        GAME_VAR(uint16_t, 0xa57800) =
                            inc_index_word(GAME_VAR(uint16_t, 0xa57800));
                        return 0u;
                    }

                    if (id16 == 0x04ceu) {
                        CALL_CDECL(
                            0x5b9170u,
                            (other ? 0x8000u : 0u) | 0x8bu,
                            idx, 1u, 0u
                        );
                        if (flag23 == 0u &&
                            (FIELD(uint8_t, (void *)0xa55d7a, off) & 0x3cu) == 0x04u) {
                            CALL_CDECL(0x577840u, other, idx, 0u, 0u);
                        }
                        GAME_VAR(uint16_t, 0xa57800) =
                            inc_index_word(GAME_VAR(uint16_t, 0xa57800));
                        return 0u;
                    }
                }

                GAME_VAR(uint16_t, 0xa57800) =
                    inc_index_word(GAME_VAR(uint16_t, 0xa57800));
            }
        }
        GAME_VAR(uint16_t, 0xa577fe) =
            inc_state_word(GAME_VAR(uint16_t, 0xa577fe));
        return 0u;

    case 5:
        for (uint32_t outer = 0u; outer < 2u; ++outer) {
            uint32_t u = outer ^ side;
            uint32_t baseOff = (u & 1u) * 0xd44u;

            for (uint32_t k = 0u; k < 5u; ++k) {
                uint32_t j = 5u + k;
                uint32_t off = baseOff + k * 0x90u;
                uint32_t ci = CALL_CDECL(0x402460u, 0x60cu);
                uint32_t cw = FIELD(uint32_t, (void *)0xa56044, off);

                if ((uint16_t)(cw & 0x0fffu) == (uint16_t)ci &&
                    (FIELD(uint8_t, (void *)0xa56044, off + 6u) & 2u) != 0u) {
                    uint32_t res = CALL_CDECL(0x56fb40u, u, j);
                    uint32_t low = res & 0xffu;

                    if (low == side) {
                        CALL_CDECL(
                            0x5b9170u,
                            (u ? 0x8000u : 0u) | 0x8bu,
                            j, 1u, 0u
                        );

                        if (flag23 == 0u &&
                            (FIELD(uint8_t, (void *)0xa56044, off + 0x8cu) & 0x20u) == 0u &&
                            (FIELD(uint8_t, (void *)0xa56044, off + 6u) & 0x3cu) == 0x04u) {
                            uint32_t cardId =
                                FIELD(uint32_t, (void *)0xa56044, off) & 0x0fffu;

                            CALL_CDECL(0x578390u, u, cardId, j);
                            FIELD(uint32_t, (void *)0xa56044, off) =
                                FIELD(uint32_t, (void *)0xa56044, off) & 0xfffff000u;

                            {
                                uint32_t ci2 = CALL_CDECL(0x402460u, 0x60cu);
                                uint32_t arg2 = (res >> 8) & 0xffu;
                                uint32_t arg3 = (u != low) ? 1u : 0u;
                                uint32_t arg4 = ci2 & 0xffffu;
                                uint32_t handled =
                                    CALL_CDECL(0x577840u, low, arg2, arg3, arg4);
                                uint32_t ci3 = CALL_CDECL(0x402460u, 0x60cu);
                                uint32_t oldCard =
                                    FIELD(uint32_t, (void *)0xa56044, off);

                                FIELD(uint32_t, (void *)0xa56044, off) =
                                    (oldCard & 0xfffff000u) | (ci3 & 0x0fffu);

                                if (handled != 0u) {
                                    CALL_CDECL(0x5779d0u, u, j, 0u, 0u);
                                }
                            }
                        }
                    }
                }
            }
        }
        GAME_VAR(uint16_t, 0xa577fe) =
            inc_state_word(GAME_VAR(uint16_t, 0xa577fe));
        return 0u;

    case 6:
        for (uint32_t outer = 0u; outer < 2u; ++outer) {
            uint32_t u = outer ^ side;
            uint32_t baseOff = (u & 1u) * 0xd44u;

            for (uint32_t idx = 0u; idx < 5u; ++idx) {
                uint32_t off = baseOff + idx * 0x90u;

                if ((FIELD(uint16_t, (void *)0xa55d74, off) & 0x0fffu) != 0u) {
                    uint32_t rc = CALL_CDECL(0x56c460u, u, idx);
                    uint32_t bVar = 0u;
                    uint32_t uStack = 0u;

                    if (u == side) {
                        uint32_t count =
                            ((uint32_t)FIELD(uint16_t, (void *)0xa55d7a, off) >> 6) & 7u;

                        if (count != 0u) {
                            CALL_CDECL(
                                0x5b9170u,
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
                        uint32_t r458 = CALL_CDECL(0x56db30u, u, idx, 0x458u);
                        if (r458 != 0u) {
                            bVar = 1u;
                        }
                    }

                    if (rc == 0u) {
                        uint32_t r8000 = CALL_CDECL(0x56dbe0u, u, idx, 0x8000u);
                        if (r8000 != 0u) {
                            bVar = 1u;
                        }
                    }

                    {
                        uint32_t r5e8 = CALL_CDECL(0x56db30u, u, idx, 0x5e8u);
                        if (r5e8 != 0u || bVar != 0u) {
                            CALL_CDECL(0x577840u, u, idx, uStack, 0u);
                        }
                    }
                }
            }
        }
        GAME_VAR(uint16_t, 0xa577fe) =
            inc_state_word(GAME_VAR(uint16_t, 0xa577fe));
        return 0u;

    case 7:
        if (flag23 != 0u) {
            return 1u;
        }
        {
            uint16_t sw = GAME_VAR(uint16_t, 0xa577fe);
            GAME_VAR(uint16_t, 0xa577fe) =
                (uint16_t)((sw & 0x00ffu) | 0x0a00u);
        }
        goto L_case10;

    case 10:
    L_case10:
        {
            uint16_t sw = GAME_VAR(uint16_t, 0xa577fe);
            uint16_t ns = inc_state_word(sw);
            GAME_VAR(uint16_t, 0xa57800) =
                (uint16_t)(GAME_VAR(uint16_t, 0xa57800) & 0x8000u);
            GAME_VAR(uint16_t, 0xa577fe) = ns;
        }
        goto L_case11;

    case 11:
    L_case11:
        for (;;) {
            uint32_t idx = (uint32_t)GAME_VAR(uint16_t, 0xa57800) & 0xffu;

            if (idx >= 10u) {
                uint16_t sw = GAME_VAR(uint16_t, 0xa577fe);
                GAME_VAR(uint16_t, 0xa577fe) =
                    (uint16_t)((sw & 0x00ffu) | 0x6400u);
                return 0u;
            }

            {
                uint32_t fn = FIELD(uint32_t, (void *)0x5dd010, idx * 4u);
                uint32_t done = CALL_CDECL(fn, side);

                if (done == 0u) {
                    return 0u;
                }
            }

            GAME_VAR(uint16_t, 0xa57800) =
                (uint16_t)(GAME_VAR(uint16_t, 0xa57800) & 0x80ffu);
            {
                uint32_t low = (uint32_t)(GAME_VAR(uint16_t, 0xa57800) & 0x00ffu);
                uint32_t delta = ((low + 1u) & 0xffu) ^ low;
                GAME_VAR(uint16_t, 0xa57800) =
                    (uint16_t)(GAME_VAR(uint16_t, 0xa57800) ^ (uint16_t)delta);
            }
        }

    case 100:
        {
            uint32_t r = CALL_CDECL(0x5699c0u, 0x593u);

            if (r != 0u) {
                GAME_VAR(uint16_t, 0xa577fe) =
                    inc_state_word(GAME_VAR(uint16_t, 0xa577fe));
                return 0u;
            }

            {
                uint32_t v =
                    (uint32_t)FIELD(uint8_t, (void *)0xa55d68, side * 0xd44u);

                if (v <= 6u) {
                    GAME_VAR(uint16_t, 0xa577fe) =
                        inc_state_word(GAME_VAR(uint16_t, 0xa577fe));
                    return 0u;
                }

                CALL_CDECL(0x5bcdc0u, side, v - 6u, 0u, 0u);
                return 0u;
            }
        }

    default:
        return 1u;
    }
}
