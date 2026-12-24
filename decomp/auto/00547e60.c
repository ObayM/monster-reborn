#include "../decomp.h"

typedef struct JoyPollInfo {
    uint32_t wXpos;    /* 0x00 */
    uint32_t wYpos;    /* 0x04 */
    uint32_t wZpos;    /* 0x08 */
    uint32_t wButtons; /* 0x0c */
} JoyPollInfo;
_Static_assert(offsetof(JoyPollInfo, wYpos) == 4 && offsetof(JoyPollInfo, wXpos) == 0 &&
               offsetof(JoyPollInfo, wButtons) == 0x0c && sizeof(JoyPollInfo) == 0x10,
               "JoyPollInfo");

typedef struct JoyPollInfoEx {
    uint32_t dwSize;         /* 0x00 */
    uint32_t dwFlags;        /* 0x04 */
    uint32_t dwXpos;         /* 0x08 */
    uint32_t dwYpos;         /* 0x0c */
    uint32_t dwZpos;         /* 0x10 */
    uint32_t dwRpos;         /* 0x14 */
    uint32_t dwUpos;         /* 0x18 */
    uint32_t dwVpos;         /* 0x1c */
    uint32_t dwButtons;      /* 0x20 */
    uint32_t dwButtonNumber; /* 0x24 */
    uint32_t dwPOV;          /* 0x28 */
    uint32_t dwReserved1;    /* 0x2c */
    uint32_t dwReserved2;    /* 0x30 */
} JoyPollInfoEx;
_Static_assert(offsetof(JoyPollInfoEx, dwSize) == 0 &&
               offsetof(JoyPollInfoEx, dwFlags) == 4 &&
               offsetof(JoyPollInfoEx, dwXpos) == 8 &&
               offsetof(JoyPollInfoEx, dwYpos) == 0x0c &&
               offsetof(JoyPollInfoEx, dwButtons) == 0x20 &&
               sizeof(JoyPollInfoEx) == 0x34,
               "JoyPollInfoEx");

/* Polls the configured joystick and records its directional/button state into the active input slot */
GAME_FN(0x547e60, THISCALL, uint32_t, Joystick_Poll_547e60, (uint8_t *self)) {
    if (FIELD(uint8_t, self, 0x208) == 0) {
        return 1;
    }

    FIELD(uint32_t, self, 0x4) = 1u - FIELD(uint32_t, self, 0x4);

    if (FIELD(int32_t, self, 0x210) <= 4) {
        JoyPollInfo info = {0};
        uint32_t joy_id = FIELD(uint32_t, self, 0x20c);

        if (CALL_STD(GAME_VAR(uint32_t, 0x5da32c), joy_id,
                     (uint32_t)(uintptr_t)&info) != 0) {
            return 2;
        }

        uint32_t y = info.wYpos & 0xffffu;
        uint32_t x = info.wXpos & 0xffffu;
        uint32_t buttons = info.wButtons & 0xffffu;

        uint32_t slot = FIELD(uint32_t, self, 0x4) << 8;
        FIELD(uint8_t, self, 0x8u + slot) =
            (uint8_t)(y < FIELD(uint32_t, self, 0x21c));

        slot = FIELD(uint32_t, self, 0x4) << 8;
        FIELD(uint8_t, self, 0x9u + slot) =
            (uint8_t)(y > FIELD(uint32_t, self, 0x220));

        slot = FIELD(uint32_t, self, 0x4) << 8;
        FIELD(uint8_t, self, 0xau + slot) =
            (uint8_t)(x < FIELD(uint32_t, self, 0x214));

        slot = FIELD(uint32_t, self, 0x4) << 8;
        FIELD(uint8_t, self, 0xbu + slot) =
            (uint8_t)(x > FIELD(uint32_t, self, 0x218));

        int32_t i = 0;
        if (FIELD(int32_t, self, 0x210) > 0) {
            do {
                uint8_t bit = (uint8_t)(buttons & 1u);
                uint32_t loop_slot = FIELD(uint32_t, self, 0x4) << 8;
                buttons >>= 1;
                FIELD(uint8_t, self, 0xcu + loop_slot + (uint32_t)i) = bit;
                i++;
            } while (i < FIELD(int32_t, self, 0x210));
        }
    } else {
        JoyPollInfoEx info_ex = {0};
        info_ex.dwSize = 0x34;
        info_ex.dwFlags = 0xff;

        uint32_t joy_id = FIELD(uint32_t, self, 0x20c);
        if (CALL_STD(GAME_VAR(uint32_t, 0x5da320), joy_id,
                     (uint32_t)(uintptr_t)&info_ex) != 0) {
            return 2;
        }

        uint32_t y = info_ex.dwYpos & 0xffffu;
        uint32_t x = info_ex.dwXpos & 0xffffu;
        uint32_t buttons = info_ex.dwButtons;

        uint32_t slot = FIELD(uint32_t, self, 0x4) << 8;
        FIELD(uint8_t, self, 0x8u + slot) =
            (uint8_t)(y < FIELD(uint32_t, self, 0x21c));

        slot = FIELD(uint32_t, self, 0x4) << 8;
        FIELD(uint8_t, self, 0x9u + slot) =
            (uint8_t)(y > FIELD(uint32_t, self, 0x220));

        slot = FIELD(uint32_t, self, 0x4) << 8;
        FIELD(uint8_t, self, 0xau + slot) =
            (uint8_t)(x < FIELD(uint32_t, self, 0x214));

        slot = FIELD(uint32_t, self, 0x4) << 8;
        FIELD(uint8_t, self, 0xbu + slot) =
            (uint8_t)(x > FIELD(uint32_t, self, 0x218));

        int32_t i = 0;
        if (FIELD(int32_t, self, 0x210) > 0) {
            do {
                uint8_t bit = (uint8_t)(buttons & 1u);
                uint32_t loop_slot = FIELD(uint32_t, self, 0x4) << 8;
                buttons >>= 1;
                FIELD(uint8_t, self, 0xcu + loop_slot + (uint32_t)i) = bit;
                i++;
            } while (i < FIELD(int32_t, self, 0x210));
        }
    }

    return 0;
}
