#include "../decomp.h"

/* card selection/dispatch state machine: 0 = scan script, 1 = validate selection, 2 = execute */
static uint8_t VR8(uint32_t a) { return *(volatile uint8_t *)&GAME_VAR(uint8_t, a); }
static uint16_t VR16(uint32_t a) { return *(volatile uint16_t *)&GAME_VAR(uint16_t, a); }
static uint32_t VR32(uint32_t a) { return *(volatile uint32_t *)&GAME_VAR(uint32_t, a); }
static void VXor16(uint32_t a, uint16_t v) { *(volatile uint16_t *)&GAME_VAR(uint16_t, a) ^= v; }

static uint16_t PR16(const uint16_t *p, uint32_t off) { return *(const volatile uint16_t *)((const uint8_t *)p + off); }
static uint8_t PR8(const uint16_t *p, uint32_t off) { return *(const volatile uint8_t *)((const uint8_t *)p + off); }
static void PW16(uint16_t *p, uint32_t off, uint16_t v) { *(volatile uint16_t *)((uint8_t *)p + off) = v; }

GAME_FN(0x5965e0, CDECLCALL, int32_t, Ask_BeastOfGilfer, (uint16_t *param_1)) {
    uint8_t buf[256] = {0};
    uint8_t state = (uint8_t)VR16(0xa55c8e);

    if (state == 0) {
        int32_t matched = 0;
        int32_t i = 0;
        PW16(param_1, 4, (uint16_t)(PR16(param_1, 4) & 0x1fff));
        if ((VR32(0xa55c94) & 0x7f00u) != 0) {
            do {
                uint8_t b1 = VR8(ADDR(Trigger_Kinds) + (uint32_t)i);
                uint16_t old = PR16(param_1, 2);
                PW16(param_1, 2, (uint16_t)((old & 0xf03f) | ((uint16_t)(b1 & 0x3f) << 6)));
                uint8_t b = VR8(ADDR(Trigger_Kinds) + (uint32_t)i);
                if (b == 0x15 || b == 0x1c) {
                    uint32_t v = CALL(Card_IdFromSerial,
                                            (uint32_t)VR8(ADDR(Trigger_Places) + 4u * (uint32_t)i));
                    if ((uint32_t)PR16(param_1, 0) == v) matched = 1;
                } else if (b == 0x1d || b == 0x1e || b == 0x1f) {
                    matched = 1;
                }
                i++;
            } while (i < (int32_t)((VR32(0xa55c94) >> 8) & 0x7fu));
        }
        if (matched) {
            int32_t r = (int32_t)CALL(Field_FindFreeSpellZone, (uint32_t)(PR8(param_1, 2) & 1));
            if (r == -1) return -1;
            r = (int32_t)CALL(Effect_CountTargets, (uint32_t)(uintptr_t)param_1);
            if (r == 0) return -1;
            uint8_t al = (uint8_t)VR16(0xa55c8e);
            uint8_t t = (uint8_t)((uint8_t)(al + 1) ^ al);
            VXor16(0xa55c8e, (uint16_t)t);
            return 0;
        }
        {
            uint32_t v = ((uint32_t)VR8(0xa54e5c) >> 1) & 3u;
            uint32_t cl = (uint32_t)(PR8(param_1, 2) & 1);
            uint16_t ax = (uint16_t)v;
            ax = (uint16_t)(ax >> (cl & 31u));
            if ((ax & 1u) == 0) CALL(Dialog_SetText, 0x107);
            return -1;
        }
    } else if (state == 1) {
        uint32_t bit_pre = (uint32_t)(PR16(param_1, 2) & 1);
        uint32_t v = ((uint32_t)VR8(0xa54e5c) >> 1) & 3u;
        uint32_t shifted = (v >> (bit_pre & 31u)) & 1u;
        if (shifted == 0) {
            uint32_t s = CALL(Card_Name, (uint32_t)PR16(param_1, 0));
            CALL(Format_ExpandString, (uint32_t)(uintptr_t)buf, 0x42, s);
            CALL(Dialog_SetText, (uint32_t)(uintptr_t)buf);
            CALL(Dialog_SetKind, 1, 0);
            uint8_t al = (uint8_t)VR16(0xa55c8e);
            uint8_t t = (uint8_t)((uint8_t)(al + 1) ^ al);
            VXor16(0xa55c8e, (uint16_t)t);
            return 0;
        }
        {
            int32_t idx = (int32_t)CALL(Cpu_PickEquipTarget,
                                              (uint32_t)(uintptr_t)param_1,
                                              (uint32_t)(1u - bit_pre),
                                              0xffffffffu, 1);
            if (idx < 0) return -1;
            uint32_t bit_mid = (uint32_t)(PR8(param_1, 2) & 1);
            uint32_t sel = 1u - bit_mid;
            uint32_t addr = ADDR(Place_Card) + 0x90u * (uint32_t)idx + 0xd44u * sel;
            uint16_t cell = VR16(addr);
            uint32_t id = CALL(Card_Kind, (uint32_t)(cell & 0xfff));
            if ((uint16_t)id == 0x547) return -1;
            uint32_t bit_post = (uint32_t)(PR8(param_1, 2) & 1);
            CALL(Effect_AddTarget, (uint32_t)(uintptr_t)param_1,
                       1u - bit_post, (uint32_t)idx);
            return 1;
        }
    } else if (state == 2) {
        if (VR16(0xa558b4) == 0) return -1;
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xe000e0u) != 0) {
            uint32_t a = VR32(0xa55044);
            uint32_t sum = VR32(0xa55048) + VR32(0xa5504c);
            uint32_t h = CALL(Effect_IsTarget, (uint32_t)(uintptr_t)param_1, a, sum);
            if (h != 0) {
                h = CALL(Ask_ConfirmTarget, (uint32_t)(uintptr_t)param_1, a, sum);
                if (h != 0) {
                    CALL(Sound_PlayMenu, 1);
                    return 1;
                }
            }
        }
        if ((VR32(0xa54e54) & 0x102u) == 0) return 0;
        uint8_t al = (uint8_t)VR16(0xa55c8e);
        uint8_t t = (uint8_t)((uint8_t)(al - 1) ^ al);
        VXor16(0xa55c8e, (uint16_t)t);
        return 0;
    }
    return 1;
}
