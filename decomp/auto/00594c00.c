#include "../decomp.h"

/* Handles per-object phase/state transitions driven by a global phase counter. */
static void inc_phase_5c8e(void) {
    uint32_t v = GAME_VAR(uint32_t, 0xa55c8e);
    GAME_VAR(uint32_t, 0xa55c8e) = (v & 0xffffff00u) | ((v + 1u) & 0xffu);
}

static void dec_phase_5c8e(void) {
    uint32_t v = GAME_VAR(uint32_t, 0xa55c8e);
    GAME_VAR(uint32_t, 0xa55c8e) = (v & 0xffffff00u) | ((v - 1u) & 0xffu);
}

GAME_FN(0x594c00, CDECLCALL, uint32_t, sub_594c00, (uint8_t *param_1)) {
    uint32_t b = GAME_VAR(uint8_t, 0xa54e5c);
    uint32_t sel = (((b >> 1) & 3u) >> (FIELD(uint16_t, param_1, 2) & 1u));

    if ((sel & 1u) == 0) {
        uint32_t idx = GAME_VAR(uint32_t, 0xa55c8e) & 0xffu;
        switch (idx) {
        case 0:
            CALL_CDECL(0x5bf800, 0x82);
            FIELD(uint16_t, param_1, 4) &= 0x1fff;
            inc_phase_5c8e();
            return 0;
        case 1:
            if ((GAME_VAR(uint32_t, 0xa54e54) & 0x102u) != 0) {
                dec_phase_5c8e();
                return 0;
            }
            CALL_CDECL(0x5929d0);
            if (CALL_CDECL(0x5aa440, 0xf0) == 0) return 0;
            {
                uint32_t uVar1 = GAME_VAR(uint32_t, 0xa55044);
                uint32_t iv2 = GAME_VAR(uint32_t, 0xa5504c) + GAME_VAR(uint32_t, 0xa55048);
                if (CALL_CDECL(0x59dc50, (uint32_t)param_1, uVar1, iv2) == 0) return 0;
                if (CALL_CDECL(0x592b00, (uint32_t)param_1, uVar1, iv2) == 0) return 0;
            }
            inc_phase_5c8e();
            return 0;
        case 2:
            CALL_CDECL(0x5bf800, 0x83);
            inc_phase_5c8e();
            return 0;
        case 3:
            if ((GAME_VAR(uint32_t, 0xa54e54) & 0x102u) != 0) {
                dec_phase_5c8e();
                return 0;
            }
            CALL_CDECL(0x5929d0);
            if (CALL_CDECL(0x5aa440, 0xf0) == 0) return 0;
            {
                uint32_t uVar1 = GAME_VAR(uint32_t, 0xa55044);
                uint32_t iv2 = GAME_VAR(uint32_t, 0xa5504c) + GAME_VAR(uint32_t, 0xa55048);
                uint32_t r = CALL_CDECL(0x583440, (uint32_t)param_1, 0);
                uint32_t expected = ((iv2 & 0xffu) << 8) | (uVar1 & 0xffu);
                if (r == expected) return 0;
                if (CALL_CDECL(0x59dc50, (uint32_t)param_1, uVar1, iv2) == 0) return 0;
                if (CALL_CDECL(0x592b00, (uint32_t)param_1, uVar1, iv2) == 0) return 0;
            }
            inc_phase_5c8e();
            return 0;
        case 4:
            CALL_CDECL(0x5bf800, 0x84);
            inc_phase_5c8e();
            return 0;
        case 5:
            if ((GAME_VAR(uint32_t, 0xa54e54) & 0x102u) == 0) {
                CALL_CDECL(0x5929d0);
                if (CALL_CDECL(0x5aa440, 0xf00000) != 0) {
                    uint32_t uVar1 = GAME_VAR(uint32_t, 0xa55044);
                    uint32_t iv2 = GAME_VAR(uint32_t, 0xa5504c) + GAME_VAR(uint32_t, 0xa55048);
                    if (CALL_CDECL(0x59dc50, (uint32_t)param_1, uVar1, iv2) != 0) {
                        if (CALL_CDECL(0x592b00, (uint32_t)param_1, uVar1, iv2) != 0) return 1;
                    }
                }
                return 0;
            }
            dec_phase_5c8e();
            return 0;
        default:
            return 1;
        }
    }

    FIELD(uint16_t, param_1, 4) &= 0x1fff;

    int32_t r = (int32_t)CALL_CDECL(0x5b3d80, (uint32_t)param_1,
                                    FIELD(uint16_t, param_1, 2) & 1u,
                                    (uint32_t)-1, (uint32_t)-1, (uint32_t)-1);
    if (r < 0) return 1;
    if (CALL_CDECL(0x592b00, (uint32_t)param_1,
                   FIELD(uint16_t, param_1, 2) & 1u, (uint32_t)r) == 0) return 1;

    r = (int32_t)CALL_CDECL(0x5b3d80, (uint32_t)param_1,
                            FIELD(uint16_t, param_1, 2) & 1u,
                            (uint32_t)-1, (uint32_t)-1, (uint32_t)r);
    if (r < 0) return 1;
    if (CALL_CDECL(0x592b00, (uint32_t)param_1,
                   FIELD(uint16_t, param_1, 2) & 1u, (uint32_t)r) == 0) return 1;

    r = (int32_t)CALL_CDECL(0x5b3d80, (uint32_t)param_1,
                            1u - (FIELD(uint16_t, param_1, 2) & 1u),
                            1u, 0u, (uint32_t)-1);
    if (r < 0) return 1;
    CALL_CDECL(0x592b00, (uint32_t)param_1,
               1u - (FIELD(uint16_t, param_1, 2) & 1u), (uint32_t)r);
    return 1;
}
