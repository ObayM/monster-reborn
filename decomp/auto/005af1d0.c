#include "../decomp.h"

/* Selects the best matching entry from one of two tables in the given base structure. */
GAME_FN(0x5af1d0, CDECLCALL, uint32_t, SelectBestEntry_5af1d0, (uint8_t *base, uint32_t param_2)) {
    uint32_t bestScore = 0xffffffffu;
    uint32_t bestIndex = 0xffffffffu;
    uint32_t esi = (param_2 & 1u) * 0xd44u;

    if (GAME_VAR(uint8_t, 0xa55d68 + esi) != 0) {
        uint32_t i = 0;
        do {
            uint32_t card = (uint32_t)(*(uint16_t *)(base + esi + 0x6d0u + i * 4u)) & 0xfffu;
            if (card != 0) {
                uint32_t v = (uint16_t)CALL_CDECL(0x4025d0, card);
                if (v < 0x15u) {
                    if (CALL_CDECL(0x567a00, card) == 0) {
                        uint32_t id = CALL_CDECL(0x4022e0, card);
                        if (CALL_CDECL(0x5ae3e0, param_2, 1u, id) == 0) {
                            uint32_t score = (uint32_t)(uint16_t)CALL_CDECL(0x4027b0, card);
                            if ((int32_t)bestScore < (int32_t)score) {
                                uint32_t attr = (uint32_t)(uint16_t)CALL_CDECL(0x4026c0, card);
                                if (attr > 4u) {
                                    bestScore = score;
                                    bestIndex = i;
                                }
                            }
                        }
                    }
                }
            }
            i++;
        } while ((int32_t)i < (int32_t)(uint32_t)GAME_VAR(uint8_t, 0xa55d68 + esi));

        if ((int32_t)bestIndex > -1) {
            return bestIndex;
        }
    }

    if (GAME_VAR(uint8_t, 0xa55d68 + esi) != 0) {
        uint32_t i = 0;
        do {
            uint32_t card = (uint32_t)(*(uint16_t *)(base + esi + 0x6d0u + i * 4u)) & 0xfffu;
            if (card != 0) {
                uint32_t v = (uint16_t)CALL_CDECL(0x4025d0, card);
                if (v < 0x15u) {
                    if (CALL_CDECL(0x567a00, card) == 0) {
                        uint32_t id = CALL_CDECL(0x4022e0, card);
                        if (CALL_CDECL(0x5ae3e0, param_2, 1u, id) == 0) {
                            uint32_t score = (uint32_t)(uint16_t)CALL_CDECL(0x4027b0, card);
                            if ((int32_t)bestScore < (int32_t)score) {
                                bestScore = score;
                                bestIndex = i;
                            }
                        }
                    }
                }
            }
            i++;
        } while ((int32_t)i < (int32_t)(uint32_t)GAME_VAR(uint8_t, 0xa55d68 + esi));
    }

    return bestIndex;
}
