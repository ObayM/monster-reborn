#include "../decomp.h"

static void AdvanceState_5a3af0(void)
{
    uint32_t s = (uint32_t)GAME_VAR(uint8_t, 0x00a577fcu);
    uint16_t t = (uint16_t)((((s + 1u) & 0xffu) ^ s) & 0xffu);
    GAME_VAR(uint16_t, 0x00a577fcu) ^= t;
}

/* processes the current state-machine step and advances it on normal completion */
GAME_FN(0x5a3af0, CDECLCALL, uint32_t, sub_5a3af0, (uint32_t arg))
{
    uint32_t state = (uint32_t)GAME_VAR(uint8_t, 0x00a577fcu);

    switch (state) {
    case 0: {
        uint32_t side = (uint32_t)GAME_VAR(uint8_t, 0x00a577fau) & 1u;
        CALL_CDECL(0x598590, side, 0x16u, 0u);
        AdvanceState_5a3af0();
        return 0;
    }

    case 1: {
        for (int outer = 0; outer < 2; ++outer) {
            uint32_t side = ((uint32_t)GAME_VAR(uint8_t, 0x00a577fau) & 1u) ^ (uint32_t)outer;

            for (int j = 0; j < 5; ++j) {
                uint32_t off = (side & 1u) * 0xd44u + (uint32_t)j * 0x90u;
                uint32_t cardid = (uint32_t)GAME_VAR(uint16_t, 0x00a55d74u + off) & 0xfffu;

                if (CALL_CDECL(0x569790, side, (uint32_t)j, 0x540u) != 0) {
                    uint16_t flags = GAME_VAR(uint16_t, 0x00a55d7au + off);
                    if ((flags & 0x200u) == 0 && (flags & 1u) == 0) {
                        uint32_t packed = (((uint32_t)j & 0xffu) << 8) | (side & 0xffu);
                        CALL_CDECL(0x578390, side, cardid, (uint32_t)j);
                        CALL_CDECL(0x575190, side, (uint32_t)j, 0u, 0u, 0u);
                        CALL_CDECL(0x574900, side, (uint32_t)j, 0x540u, 1u);
                        CALL_CDECL(0x5747e0, side, cardid, packed, 0x2cu);
                    }
                }
            }
        }
        AdvanceState_5a3af0();
        return 0;
    }

    case 2: {
        for (int outer = 0; outer < 2; ++outer) {
            uint32_t side = ((uint32_t)GAME_VAR(uint8_t, 0x00a577fau) & 1u) ^ (uint32_t)outer;

            for (int j = 0; j < 5; ++j) {
                if (CALL_CDECL(0x56db30, side, (uint32_t)j, 0x49eu) != 0) {
                    uint32_t v7 = CALL_CDECL(0x402460, 0x49eu);
                    CALL_CDECL(0x578400, side, v7);
                    uint32_t v4 = CALL_CDECL(0x402460, 0x49eu);
                    CALL_CDECL(0x577840, side, (uint32_t)j, 1u, v4 & 0xffffu);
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
                uint32_t cardid = (uint32_t)GAME_VAR(uint16_t, 0x00a55d74u + off) & 0xfffu;

                if ((CALL_CDECL(0x4022e0, cardid) & 0xffffu) == 0x52fu) {
                    if ((GAME_VAR(uint8_t, 0x00a55d7au + off) & 2u) != 0) {
                        int32_t slot = (int32_t)CALL_CDECL(0x56da10, (uint32_t)outer, (uint32_t)j, 0x52fu);

                        if (slot >= 0) {
                            uint32_t idx = side * 0x6a2u + (uint32_t)j * 0x48u + (uint32_t)slot;
                            uint16_t w = GAME_VAR(uint16_t, 0x00a55dc0u + idx * 2u);
                            uint32_t var6 = ((uint32_t)w >> 4) & 0xfu;
                            uint32_t var2 = ((uint32_t)w >> 8) & 0xffu;

                            int32_t a = (int32_t)CALL_CDECL(0x56a400, var6);
                            uint32_t b = CALL_CDECL(0x5687d0, var2);

                            if (a >= 0 && ((b >> 8) & 0xffu) == 0x0eu) {
                                uint32_t packed2 = (((uint32_t)a & 0xffu) << 8) | var6;
                                uint32_t packed3 = (((uint32_t)j & 0xffu) << 8) | ((uint32_t)outer & 0xffu);

                                CALL_CDECL(0x578390, (uint32_t)outer, cardid, (uint32_t)j);
                                CALL_CDECL(0x576110, b & 0xffu, 0x0eu, var2, var6, (uint32_t)a, 1u, 0u);
                                CALL_CDECL(0x5749b0, var6, packed2, packed3, 4u);
                                CALL_CDECL(0x574900, (uint32_t)outer, (uint32_t)j, 0x52fu, 0u);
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
            if (CALL_CDECL(0x5709d0, (uint32_t)i, 0x53cu) != 0) {
                uint32_t id = CALL_CDECL(0x402460, 0x53cu);
                uint32_t packed = (id & 0xffffu) | ((uint32_t)i << 31) | 0x005f0000u;
                uint32_t r = CALL_CDECL(0x5ba490, packed, 0u, 0u);

                if (r != 0)
                    return 0;

                CALL_CDECL(0x5797c0, (uint32_t)i, 0x53cu, 0u);
                return 0;
            }
        }
        AdvanceState_5a3af0();
        return 0;
    }

    case 5: {
        for (int outer = 0; outer < 2; ++outer) {
            uint32_t side = ((uint32_t)GAME_VAR(uint8_t, 0x00a577fau) & 1u) ^ (uint32_t)outer;

            for (int j = 0; j < 5; ++j) {
                uint32_t off = (side & 1u) * 0xd44u + (uint32_t)j * 0x90u;
                if ((GAME_VAR(uint32_t, 0x00a55d74u + off) & 0xfffu) != 0) {
                    CALL_CDECL(0x574900, side, (uint32_t)j, 0x3deu, 1u);
                }
            }
        }
        AdvanceState_5a3af0();
        return 0;
    }

    case 6: {
        uint32_t mask = 0;

        for (int outer = 0; outer < 2; ++outer) {
            uint32_t side = ((uint32_t)GAME_VAR(uint8_t, 0x00a577fau) & 1u) ^ (uint32_t)outer;

            for (int j = 0; j < 5; ++j) {
                uint32_t off = (side & 1u) * 0xd44u + (uint32_t)j * 0x90u;

                if ((GAME_VAR(uint32_t, 0x00a55d74u + off) & 0xfffu) != 0 &&
                    CALL_CDECL(0x56db30, side, (uint32_t)j, 0x3b1u) != 0) {
                    uint32_t shift = ((side << 4) + (uint32_t)j) & 31u;
                    mask |= 1u << shift;
                }
            }
        }

        CALL_CDECL(0x5777f0, 1u - arg, 0u, mask);
        AdvanceState_5a3af0();
        return 0;
    }

    default: {
        uint32_t a = arg;
        CALL_CDECL(0x5797c0, a, 0x602u, 1u);

        if (CALL_CDECL(0x5709d0, a, 0x246u) != 0) {
            CALL_CDECL(0x5797c0, a, 0x246u, 1u);
            GAME_VAR(uint16_t, 0x00a577fau) =
                (uint16_t)(GAME_VAR(uint16_t, 0x00a577fau) & 0x00ffu);
            GAME_VAR(uint16_t, 0x00a577fcu) =
                (uint16_t)(GAME_VAR(uint16_t, 0x00a577fcu) & 0xff00u);
            return 0;
        }

        return 1;
    }
    }
}
