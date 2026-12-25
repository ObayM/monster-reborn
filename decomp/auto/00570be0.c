#include "../decomp.h"

/* searches one side's 2-byte slot list for a type-0xd entry whose card id is 0x2fa and whose second byte matches the key built from *param_2; returns the 1-based slot index or 0 */
GAME_FN(0x570be0, CDECLCALL, int32_t, Field_FindSlot, (uint32_t side, uint32_t *key)) {
    uint32_t v = *key;
    int32_t i = 0;
    uint32_t want = ((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2;
    uint32_t p = side & 1;
    uint32_t base = p * 0xd44;

    if (GAME_VAR(uint16_t, Player_MarkCount + base) != 0) {
        uint32_t addr = Player_MarkKind + base;
        do {
            if ((GAME_VAR(uint8_t, addr) & 0xf) == 0xd) {
                uint16_t id = (uint16_t)CALL(Card_FromKind, 0x2fa);
                if (GAME_VAR(uint16_t, addr - 0x40) == id &&
                    (uint32_t)GAME_VAR(uint8_t, addr + 1) == want) {
                    return i + 1;
                }
            }
            i++;
            addr += 2;
        } while (i < (int32_t)(uint32_t)GAME_VAR(uint16_t, Player_MarkCount + base));
    }
    return 0;
}
