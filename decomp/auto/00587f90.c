#include "../decomp.h"

/* state-machine step: dispatches on the low byte of a 16-bit state word at Ask_RunStep */
GAME_FN(0x587f90, CDECLCALL, uint16_t, sub_587f90, (uint8_t *param_1)) {
    uint8_t buf[256];
    uint32_t state = GAME_VAR(uint8_t, Ask_RunStep);

    if ((param_1[4] & 4) != 0) {
        return 0;
    }

    switch (state) {
    case 100:
        (void)CALL(Trigger_Release);
        return 0;

    case 0x7d: {
        uint32_t ram = GAME_VAR(uint16_t, Ask_RunStep);
        uint32_t u4 = (((ram & 0xff00u) + 0x100u) ^ (ram & 0xffu));
        GAME_VAR(uint16_t, Ask_RunStep) = (uint16_t)u4;
        return (((u4 & 0xff00u) < 0x200u) ? 0x1bu : 0u) + 100u;
    }

    case 0x7e:
        if (GAME_VAR(uint16_t, Dialog_Answer) != 0) {
            uint32_t ptr;
            uint16_t u1;

            if ((GAME_VAR(uint32_t, Input_Pressed) & 0x102u) != 0) {
                return 0x7f;
            }
            if (CALL(Pick_ClickedOn, 1u) == 0) {
                return 0x7e;
            }

            ptr = Player_Hand + 4 * (GAME_VAR(uint32_t, Cursor_Index)
                  + (uint32_t)(param_1[2] & 1) * 0x351u);
            u1 = *(uint16_t *)(uintptr_t)ptr;

            if ((int16_t)CALL(Card_Type, (uint32_t)(u1 & 0xfffu)) != 1) {
                return 0x7e;
            }
            if ((int32_t)CALL(Card_IsSpecialSummonOnly, (uint32_t)(u1 & 0xfffu)) != 0) {
                return 0x7e;
            }
            if (CALL(Pick_IsConfirmed) == 0) {
                return 0x7e;
            }

            {
                uint32_t idx = (uint32_t)(param_1[2] & 1);
                ptr = Player_Hand + 4 * (GAME_VAR(uint32_t, Cursor_Index) + idx * 0x351u);
                (void)CALL(Summon_SpecialAsk, idx, ptr, 1u, 0u, 0xbu,
                                 GAME_VAR(uint32_t, Cursor_Index));
            }
            return 0x7d;
        }
        break;

    case 0x80: {
        uint8_t b, d;

        GAME_VAR(uint16_t, Ask_RunStep) &= 0x00ffu;
        b = GAME_VAR(uint8_t, Ask_RunStep);
        d = (uint8_t)((b - 1) ^ b);
        GAME_VAR(uint16_t, Ask_RunStep) ^= (uint16_t)d;

        (void)CALL(Trigger_Hold);
    }
        /* fall through */

    case 0x7f: {
        int32_t r = (int32_t)CALL(CheckSlotEntries_580360, (uint32_t)(uintptr_t)param_1, 0u, 0u);
        if (r != 0) {
            if (GAME_VAR(uint8_t, 0x00a55c8b) != 0) {
                (void)CALL(Dialog_SetText, 0x23u);
                (void)CALL(Dialog_SetKind, 1u, 0u);
                return 0x7e;
            }
            (void)CALL(Format_ExpandString, (uint32_t)(uintptr_t)buf, 0x24u, 0x1f5u);
            (void)CALL(Dialog_SetText, (uint32_t)(uintptr_t)buf);
            GAME_VAR(uint16_t, Dialog_Answer) = 1;
            return 0x7e;
        }
        break;
    }

    default:
        return 0;
    }

    return 100;
}
