#include "../decomp.h"

/* state-machine step: dispatches on the low byte of a 16-bit state word at 0xa55c8a */
GAME_FN(0x587f90, CDECLCALL, uint16_t, sub_587f90, (uint8_t *param_1)) {
    uint8_t buf[256];
    uint32_t state = GAME_VAR(uint8_t, 0x00a55c8a);

    if ((param_1[4] & 4) != 0) {
        return 0;
    }

    switch (state) {
    case 100:
        (void)CALL_CDECL(0x00579890);
        return 0;

    case 0x7d: {
        uint32_t ram = GAME_VAR(uint16_t, 0x00a55c8a);
        uint32_t u4 = (((ram & 0xff00u) + 0x100u) ^ (ram & 0xffu));
        GAME_VAR(uint16_t, 0x00a55c8a) = (uint16_t)u4;
        return (((u4 & 0xff00u) < 0x200u) ? 0x1bu : 0u) + 100u;
    }

    case 0x7e:
        if (GAME_VAR(uint16_t, 0x00a558b4) != 0) {
            uint32_t ptr;
            uint16_t u1;

            if ((GAME_VAR(uint32_t, 0x00a54e54) & 0x102u) != 0) {
                return 0x7f;
            }
            if (CALL_CDECL(0x005aa440, 1u) == 0) {
                return 0x7e;
            }

            ptr = 0x00a56434u + 4 * (GAME_VAR(uint32_t, 0x00a5504c)
                  + (uint32_t)(param_1[2] & 1) * 0x351u);
            u1 = *(uint16_t *)(uintptr_t)ptr;

            if ((int16_t)CALL_CDECL(0x004025d0, (uint32_t)(u1 & 0xfffu)) != 1) {
                return 0x7e;
            }
            if ((int32_t)CALL_CDECL(0x00567a00, (uint32_t)(u1 & 0xfffu)) != 0) {
                return 0x7e;
            }
            if (CALL_CDECL(0x005aa480) == 0) {
                return 0x7e;
            }

            {
                uint32_t idx = (uint32_t)(param_1[2] & 1);
                ptr = 0x00a56434u + 4 * (GAME_VAR(uint32_t, 0x00a5504c) + idx * 0x351u);
                (void)CALL_CDECL(0x005adb10, idx, ptr, 1u, 0u, 0xbu,
                                 GAME_VAR(uint32_t, 0x00a5504c));
            }
            return 0x7d;
        }
        break;

    case 0x80: {
        uint8_t b, d;

        GAME_VAR(uint16_t, 0x00a55c8a) &= 0x00ffu;
        b = GAME_VAR(uint8_t, 0x00a55c8a);
        d = (uint8_t)((b - 1) ^ b);
        GAME_VAR(uint16_t, 0x00a55c8a) ^= (uint16_t)d;

        (void)CALL_CDECL(0x00579810);
    }
        /* fall through */

    case 0x7f: {
        int32_t r = (int32_t)CALL_CDECL(0x00580360, (uint32_t)(uintptr_t)param_1, 0u, 0u);
        if (r != 0) {
            if (GAME_VAR(uint8_t, 0x00a55c8b) != 0) {
                (void)CALL_CDECL(0x005bf800, 0x23u);
                (void)CALL_CDECL(0x005bf9a0, 1u, 0u);
                return 0x7e;
            }
            (void)CALL_CDECL(0x005bdf40, (uint32_t)(uintptr_t)buf, 0x24u, 0x1f5u);
            (void)CALL_CDECL(0x005bf800, (uint32_t)(uintptr_t)buf);
            GAME_VAR(uint16_t, 0x00a558b4) = 1;
            return 0x7e;
        }
        break;
    }

    default:
        return 0;
    }

    return 100;
}
