#include "../types/duel.h"

/* a field spell always has its own place free, anything else needs an empty spell or trap place */
GAME_FN(0x56a430, CDECLCALL, uint32_t, Field_HasRoomForSpell, (uint32_t player, uint32_t kind)) {
    uint16_t icon = (uint16_t)CALL(Card_SpellIcon, kind);
    if (icon != 2) {
        uint32_t side = player & 1;
        uint32_t *card = (uint32_t *)(ADDR(SpellPlace_Card) + side * 3396);
        int32_t place = PLACE_SPELL;
        while ((*card & 0xfff) != 0) {
            place++;
            card = (uint32_t *)((uint8_t *)card + 0x90);
            if (place >= 10) {
                return 0;
            }
        }
    }
    return 1;
}
