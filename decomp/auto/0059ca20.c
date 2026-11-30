#include "../decomp.h"

/* per-player, per-slot check: fires two event calls for slots whose card id matches Card_GetIntID(0x62) and whose flags match */
GAME_FN(0x59ca20, CDECLCALL, void, sub_59ca20_59ca20, (uint32_t param_1)) {
    int32_t n = (int32_t)CALL_CDECL(0x569b00, 0x52);
    if (n <= 0) return;
    for (uint32_t p = 0; (int32_t)p < 2; p++) {
        uint32_t base = 0xa55d74 + (p & 1) * 0x351 * 4;
        uint32_t ev = (p != 0) ? 0x8000 : 0;
        for (int32_t i = 0; i < 5; i++) {
            uint32_t slot = base + (uint32_t)i * 0x90;
            uint16_t id = (uint16_t)CALL_CDECL(0x402460, 0x62);
            if ((uint16_t)(FIELD(uint32_t, slot, 0) & 0xfff) == id &&
                (FIELD(uint16_t, slot, 6) & 2) != 0) {
                if ((FIELD(uint16_t, slot, 6) & 0x200) != 0) {
                    CALL_CDECL(0x578390, p, (uint32_t)(FIELD(uint16_t, slot, 0) & 0xfff), (uint32_t)i);
                    CALL_CDECL(0x5b9170, ev | 0x94, (uint32_t)i, 0, 0);
                }
                if (p == param_1 && (uint8_t)(FIELD(uint8_t, slot, 6) & 0x3c) < 0x10) {
                    CALL_CDECL(0x578390, p, (uint32_t)(FIELD(uint16_t, slot, 0) & 0xfff), (uint32_t)i);
                    CALL_CDECL(0x5b9170, ev | 0x8b, (uint32_t)i, 1, 0);
                }
            }
        }
    }
}
