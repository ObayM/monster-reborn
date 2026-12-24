#include "../decomp.h"

/* handles a game input event based on a state/mode byte and the event payload */
GAME_FN(0x58f4b0, CDECLCALL, uint32_t, sub_58f4b0, (uint8_t *p1, uint8_t *p2)) {
    if ((FIELD(uint8_t, p1, 4) & 4u) != 0) {
        return 0;
    }

    uint32_t mode = (uint32_t)GAME_VAR(uint8_t, 0xa55c8a);

    if (mode == 0x7eu) {
        if (p2 != (uint8_t *)0) {
            uint32_t value = (uint32_t)FIELD(uint16_t, p2, 0);
            uint32_t bits = CALL_CDECL(0x4025d0, value);
            if ((bits & 0xffffu) == 0x16u) {
                uint32_t payload = (uint32_t)FIELD(uint16_t, p2, 2);
                uint8_t flags = FIELD(uint8_t, p2, 4);
                FIELD(uint8_t, p2, 4) = (uint8_t)(flags | 0x0eu);

                uint32_t arg1 = ((bits & 0xffff0000u) | payload) << 15;
                arg1 |= 0xb1u;
                uint32_t arg2 = (payload >> 1) & 0x1fu;

                CALL_CDECL(0x5b9170, arg1, arg2, 1u, 0u);

                uint32_t payload2 = (uint32_t)FIELD(uint16_t, p2, 2);
                uint32_t result = CALL_CDECL(
                    0x5778b0,
                    (uint32_t)(uintptr_t)p1,
                    payload2 & 1u,
                    (payload2 >> 1) & 0x1fu
                );
                return result & 0xffff0000u;
            }
            return bits & 0xffff0000u;
        }
        return 0;
    }

    if (mode == 0x7fu) {
        if (GAME_VAR(uint16_t, 0xa57822) != 0) {
            uint32_t side = 1u - ((uint32_t)FIELD(uint8_t, p1, 2) & 1u);
            uint32_t result = CALL_CDECL(0x5bce00, side, 1u, 0u, 1u);
            return result & 0xffff0000u;
        }
        return 0x7eu;
    }

    if (mode == 0x80u) {
        uint32_t result = CALL_CDECL(0x5699c0, 0x49cu);
        if (result != 0) {
            return (result & 0xffff0000u) | 0x7eu;
        }

        uint32_t side = 1u - ((uint32_t)FIELD(uint8_t, p1, 2) & 1u);
        result = CALL_CDECL(0x57f130, side, 1u, 0u, 0u, 1u);
        if (result == 0) {
            return 0x7eu;
        }

        uint32_t side2 = 1u - ((uint32_t)FIELD(uint8_t, p1, 2) & 1u);
        result = CALL_CDECL(0x5bcf40, side2, 0x529u);
        return (result & 0xffff0000u) | 0x7fu;
    }

    return (mode - 0x80u) & 0xffff0000u;
}
