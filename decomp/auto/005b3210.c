#include "../decomp.h"

/* the computer destroys an ongoing spell the other player played: field, equip or continuous */
GAME_FN(0x5b3210, CDECLCALL, uint32_t, Cpu_WantsToHitPlayedSpell, (uint32_t card, uint32_t spell)) {
    if (spell != 0 && ((FIELD(uint8_t, card, 2) ^ FIELD(uint8_t, spell, 2)) & 1) != 0) {
        uint32_t icon = CALL(Card_SpellIcon, (spell & 0xffff0000) | FIELD(uint16_t, spell, 0)) & 0xffff;
        if (icon >= 2 && icon <= 4) {
            return 1;
        }
    }
    return 0;
}
