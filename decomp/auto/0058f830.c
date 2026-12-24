#include "../decomp.h"

/* Dispatches a card action based on the current mode and returns the resulting 16-bit mode code in EAX's low half. */
GAME_FN(0x58f830, CDECLCALL, uint32_t, sub_58f830, (uint32_t param_1)) {
    uint32_t r = CALL_CDECL(0x583440, param_1, 0);
    uint32_t uVar4 = r & 0xffu;
    uint32_t uVar3 = (r >> 8) & 0xffu;
    uint32_t idx = uVar3 * 0x90u + (uVar4 & 1u) * 0xd44u;
    uint32_t value = *(const uint16_t *)((const uint8_t *)0xa55d74 + idx) & 0xfffu;
    uint32_t mode = GAME_VAR(uint8_t, 0xa55c8a);

    if (mode == 0x7eu) {
        uint32_t eax = CALL_CDECL(0x567990, value);
        if (eax != 0) {
            eax = CALL_CDECL(0x577880, param_1, uVar4, uVar3);
            return eax & 0xffff0000u;
        }
        eax = CALL_CDECL(0x575160, uVar4, uVar3, 0);
        return eax & 0xffff0000u;
    }
    if (mode == 0x7fu) {
        CALL_CDECL(0x578430, uVar4, value);
        uint32_t ev1 = ((uVar4 != 0 ? 0x8000u : 0u) | 0xf1u);
        uint32_t eax = CALL_CDECL(0x5b9170, ev1, 0xfu, 0, 0);
        return (eax & 0xffff0000u) | 0x7eu;
    }
    if (mode == 0x80u) {
        uint32_t eax = CALL_CDECL(0x583470, param_1, 0, 0);
        if (eax != 0) {
            uint16_t flags = *(const uint16_t *)((const uint8_t *)0xa55d74 + 6 + idx);
            if ((flags & 2u) == 0 && (flags & 1u) != 0) {
                eax = CALL_CDECL(0x575160, uVar4, uVar3, 1);
                return (eax & 0xffff0000u) | 0x7fu;
            }
        }
        return eax & 0xffff0000u;
    }
    return 0;
}
