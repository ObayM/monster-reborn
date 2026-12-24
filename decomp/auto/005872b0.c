#include "../decomp.h"

/* state-machine handler for global states 0x78..0x80, validating a table entry and dispatching events */
GAME_FN(0x5872b0, CDECLCALL, uint32_t, sub_5872b0, (uint16_t *param_1)) {
    if ((((uint8_t *)param_1)[4] & 4u) != 0) {
        return 0;
    }

    uint16_t *p = param_1;
    uint16_t first = p[0];
    uint16_t second = p[1];

    uint32_t savedEdi = ORIG_STACK(uint32_t, 0x00);
    *(uint32_t *)((uint8_t *)guest_frame() + 0x14) =
        (savedEdi & 0xffff0000u) | (uint32_t)first;

    uint32_t parity = (uint32_t)second & 1u;
    uint32_t index = ((uint32_t)second >> 1) & 0x1fu;
    uint32_t entry = *(volatile uint32_t *)(uintptr_t)(
        0xa55d74u + index * 0x90u + parity * 0xd44u);

    if ((entry & 0xfffu) != (uint32_t)first) {
        return 0;
    }

    uint32_t state = (uint32_t)GAME_VAR(uint8_t, 0xa55c8a);

    switch (state - 0x78u) {
    case 0: {
        uint16_t id = (uint16_t)CALL_CDECL(0x4022e0, (uint32_t)first);

        if (id < 0x483u) {
            if (id == 0x482u) {
                uint16_t cur = *(volatile uint16_t *)((uint8_t *)p + 2);
                uint32_t code = ((uint32_t)(cur & 1u) << 15) | 0x1au;
                CALL_CDECL(0x5b9170, code, 1u, 0u, 0u);
                return 0;
            }
            if (id == 0x2efu || id == 0x409u) {
                uint16_t cur = *(volatile uint16_t *)((uint8_t *)p + 2);
                uint32_t code = ((uint32_t)(cur & 1u) << 15) | 0x19u;
                CALL_CDECL(0x5b9170, code, 1u, 0u, 0u);
                return 0;
            }
        } else if (id == 0x601u) {
            uint16_t cur = *(volatile uint16_t *)((uint8_t *)p + 2);
            uint32_t code = ((uint32_t)(cur & 1u) << 15) | 0x1bu;
            CALL_CDECL(0x5b9170, code, 1u, 0u, 0u);
        }
        return 0;
    }

    case 5: {
        uint8_t counter = (uint8_t)(GAME_VAR(uint8_t, 0xa55c8c) + 1u);
        GAME_VAR(uint8_t, 0xa55c8c) = counter;

        if (counter < 0x0bu) {
            return 0x7eu;
        }

        uint32_t old = (uint32_t)GAME_VAR(uint8_t, 0xa55c8b);
        uint16_t tmp = (uint16_t)(old * 0x100u + 0x100u);
        GAME_VAR(uint8_t, 0xa55c8b) = (uint8_t)(tmp >> 8);
        return 0x78u + ((tmp < 0x200u) ? 7u : 0u);
    }

    case 6: {
        uint32_t chosen = parity;
        if (GAME_VAR(uint8_t, 0xa55c8b) == 0) {
            chosen = 1u - parity;
        }

        uint32_t col = chosen & 1u;
        uint32_t row = (uint32_t)GAME_VAR(uint8_t, 0xa55c8c);
        uint32_t raw = *(volatile uint32_t *)(uintptr_t)(
            0xa55d74u + row * 0x90u + col * 0xd44u);
        uint32_t key = raw & 0xfffu;

        if (key != 0u && (chosen != parity || row != index)) {
            uint8_t flags = *(volatile uint8_t *)(uintptr_t)(
                0xa55d7au + row * 0x90u + col * 0xd44u);

            if ((flags & 2u) != 0) {
                uint32_t result = 0;
                uint16_t id =
                    (uint16_t)CALL_CDECL(0x4022e0, (uint32_t)first);

                if (id < 0x483u) {
                    if (id == 0x482u) {
                        uint16_t r =
                            (uint16_t)CALL_CDECL(0x4025d0, key);
                        result = (r != 0x15u);
                    } else if (id == 0x2efu || id == 0x409u) {
                        uint16_t r =
                            (uint16_t)CALL_CDECL(0x4025d0, key);
                        result = (r == 0x15u);
                    }
                } else if (id == 0x601u) {
                    result = CALL_CDECL(0x598b50, chosen, row, key);
                }

                uint32_t raw2 = *(volatile uint32_t *)(uintptr_t)(
                    0xa55d74u + row * 0x90u + col * 0xd44u);
                uint32_t key2 = raw2 & 0xfffu;
                uint16_t id2 =
                    (uint16_t)CALL_CDECL(0x4022e0, key2);

                if (id2 != 0x603u && result != 0u) {
                    uint32_t code = (chosen << 15) | 0xb1u;
                    CALL_CDECL(0x5b9170, code, row, 1u, 0u);
                }
            }
        }
        return 0x7du;
    }

    case 7:
        GAME_VAR(uint8_t, 0xa55c8c) = 5;
        return 0x7eu;

    case 8:
        GAME_VAR(uint8_t, 0xa55c8b) = 0;
        return 0x7fu;

    default:
        return 0;
    }
}
